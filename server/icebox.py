"""Icebox K1 : lit l'Arduino (USB), prédit le temps de fonte et sert l'interface web.

Lancement :  python server/icebox.py --port COM3      (Windows)
             python server/icebox.py --port /dev/ttyACM0
             python server/icebox.py --demo           (sans Arduino, données simulées)
Puis ouvrir http://localhost:8000
"""
import argparse, csv, json, math, threading, time
from http.server import ThreadingHTTPServer, SimpleHTTPRequestHandler
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
WEB, DATA = ROOT / "web", ROOT / "data"
CFG_FILE = DATA / "config.json"
C_ICE, LF, RHO_ICE = 2.1, 334.0, 0.917   # J/g·K, J/g, g/cm³

DEFAULTS = {
    "ice_L_cm": 5.0, "ice_W_cm": 5.0, "ice_H_cm": 5.0, "ice_mass_g": None, "freezer_C": None,
    "box_L_cm": 12.6, "box_W_cm": 12.6, "box_H_cm": 14.8, "wall_mm": 8.0, "lambda": 0.13,
    "h_in": 7.0, "h_out": 8.0, "offsets": [0.0, 0.0], "laser_change_pct": 30.0,
    "K_cal": None, "cal_dT_mean": None, "cal_Text_mean": None,
}


# ---------- Modèle (mêmes formules que le Google Sheet) ----------

def k_theory(c):
    """Conductance de la boîte A / (1/h_in + e/λ + 1/h_out), en W/K."""
    e = c["wall_mm"] / 10
    dims_in = (c["box_L_cm"], c["box_W_cm"], c["box_H_cm"])
    dims_out = [d + 2 * e for d in dims_in]
    area = lambda L, W, H: 2 * (L * W + L * H + W * H)
    a_m2 = (area(*dims_in) + area(*dims_out)) / 2 / 1e4
    return a_m2 / (1 / c["h_in"] + c["wall_mm"] / 1000 / c["lambda"] + 1 / c["h_out"])


def ice_mass(c):
    if c["ice_mass_g"]:
        return c["ice_mass_g"]
    dims = (c["ice_L_cm"], c["ice_W_cm"], c["ice_H_cm"])
    return RHO_ICE * math.prod(dims) if all(dims) else None


def energy_needed(c):
    m = ice_mass(c)
    if m is None or c["freezer_C"] is None:
        return None
    return m * (C_ICE * (0 - c["freezer_C"]) + LF)


class Run:
    """Un essai : intègre ∫(T_ext − T_int) dt et calcule le temps restant."""

    def __init__(self, mode, cfg):
        self.mode, self.cfg = mode, cfg
        self.t0 = None
        self.rows = []            # (t_s, T_ext, T_int, dT, I, lumière)
        self.I = 0.0              # ∫ΔT dt en K·s
        self.melted_s = None
        self.pred0_s = None       # prévision figée au départ
        self.light_ref = None     # reflet du laser sur la glace, mesuré pendant les 30 premières s
        self.light_change = None  # écart au reflet de départ, en %
        self.off_since = None     # début du changement de reflet
        DATA.mkdir(exist_ok=True)
        self.file = DATA / f"{mode}_{time.strftime('%Y%m%d_%H%M%S')}.csv"
        with self.file.open("w", newline="") as f:
            csv.writer(f).writerow(["t_s", "T_ext", "T_int", "dT", "int_dT_dt", "light"])

    def add(self, clock_s, t_ext, t_int, light):
        if self.t0 is None:
            self.t0 = clock_s
        t = clock_s - self.t0
        dt_k = t_ext - t_int
        if self.rows:
            prev_t, prev_dT = self.rows[-1][0], self.rows[-1][3]
            self.I += (prev_dT + dt_k) / 2 * (t - prev_t)   # trapèzes
        row = (round(t, 1), t_ext, t_int, round(dt_k, 2), round(self.I, 1), light)
        self.rows.append(row)
        with self.file.open("a", newline="") as f:
            csv.writer(f).writerow(row)
        if self.pred0_s is None and len(self.rows) >= 30:   # après ~1 min de mesures
            self.pred0_s = self.initial_prediction()
        self.watch_laser(t, light)

    def watch_laser(self, t, light):
        """Fin de fonte = le reflet du laser change de plus de X % pendant 20 s d'affilée."""
        if light is None:
            return
        if len(self.rows) == 15 and all(r[5] is not None for r in self.rows):
            self.light_ref = sum(r[5] for r in self.rows) / 15
        if not self.light_ref:
            return
        self.light_change = 100 * abs(light - self.light_ref) / self.light_ref
        if self.light_change < self.cfg["laser_change_pct"]:
            self.off_since = None
        elif self.off_since is None:
            self.off_since = t
        elif t - self.off_since >= 20:
            self.mark_melted(self.off_since)

    def dT_now(self):
        last = self.rows[-30:]   # ~1 min à une mesure / 2 s
        return sum(r[3] for r in last) / len(last)

    def K(self):
        return self.cfg["K_cal"] or k_theory(self.cfg)

    def initial_prediction(self):
        Q, c = energy_needed(self.cfg), self.cfg
        if Q is None or not self.rows:
            return None
        if c["K_cal"] and c["cal_dT_mean"] and c["cal_Text_mean"]:
            t_ext = sum(r[1] for r in self.rows) / len(self.rows)
            dT_exp = c["cal_dT_mean"] * t_ext / c["cal_Text_mean"]   # ΔT de l'étalonnage, mis à l'échelle
        else:
            dT_exp = self.dT_now()
        return Q / (self.K() * dT_exp) if dT_exp > 0 else None

    def estimate(self):
        Q = energy_needed(self.cfg)
        if Q is None or not self.rows:
            return {}
        K, t = self.K(), self.rows[-1][0]
        received = K * self.I
        p = K * self.dT_now()
        remaining = max(0.0, (Q - received) / p) if p > 0 else None
        unc = 0.05 if self.cfg["K_cal"] else 0.25   # K étalonné : ±5 %, théorique : ±25 %
        return {
            "Q_J": round(Q), "K_W_per_K": K, "received_J": round(received), "power_W": round(p, 3),
            "ice_pct": round(max(0.0, 100 * (1 - received / Q)), 1),
            "remaining_s": remaining, "confidence_s": remaining * unc if remaining is not None else None,
            "elapsed_s": t, "prediction0_s": self.pred0_s,
        }

    def mark_melted(self, at_s=None):
        """Fin de fonte donnée par le laser arbitre. En étalonnage, calcule K."""
        if not self.rows or self.melted_s is not None:
            return
        self.melted_s = self.rows[-1][0] if at_s is None else at_s
        I_end = next(r[4] for r in self.rows if r[0] >= self.melted_s)
        Q = energy_needed(self.cfg)
        if self.mode == "calibration" and Q and I_end > 0:
            self.cfg["K_cal"] = Q / I_end
            self.cfg["cal_dT_mean"] = I_end / self.melted_s
            self.cfg["cal_Text_mean"] = sum(r[1] for r in self.rows) / len(self.rows)


# ---------- État partagé ----------

class State:
    def __init__(self, source):
        self.lock = threading.Lock()
        self.cfg = {**DEFAULTS, **(json.loads(CFG_FILE.read_text()) if CFG_FILE.exists() else {})}
        self.run, self.latest, self.last_rx, self.source = None, None, None, source

    def save_cfg(self):
        DATA.mkdir(exist_ok=True)
        CFG_FILE.write_text(json.dumps(self.cfg, indent=2))

    def on_sample(self, clock_s, raw_temps, light):
        with self.lock:
            t_ext, t_int = [v + o for v, o in zip(raw_temps, self.cfg["offsets"])]
            self.latest, self.last_rx = [t_ext, t_int, light], time.time()
            if self.run and self.run.melted_s is None:
                self.run.add(clock_s, t_ext, t_int, light)

    def led_code(self):
        with self.lock:
            if not self.run:
                return "O"
            return "M" if self.run.melted_s is not None else "R"

    def snapshot(self):
        with self.lock:
            r = self.run
            hist = r.rows[:: max(1, len(r.rows) // 300)] if r else []
            return {
                "source": self.source,
                "data_age_s": time.time() - self.last_rx if self.last_rx else None,
                "latest": self.latest, "cfg": self.cfg,
                "K_theory": k_theory(self.cfg), "ice_mass_g": ice_mass(self.cfg),
                "run": None if not r else {
                    "mode": r.mode, "melted_s": r.melted_s, "file": "/data/" + r.file.name,
                    "light_ref": r.light_ref, "light_change_pct": r.light_change,
                    "estimate": r.estimate(),
                    "history": [[row[0], row[1], row[2], row[4], row[5]] for row in hist],   # t, T_ext, T_int, ∫ΔT dt, lumière
                },
            }


# ---------- Sources de mesures ----------

def read_serial(state, port):
    import serial   # pyserial
    while True:
        try:
            with serial.Serial(port, 115200, timeout=5) as ser:
                led_sent = None
                for line in ser:
                    parts = line.decode(errors="ignore").strip().split(",")
                    if len(parts) == 5 and parts[0] == "T" and "nan" not in parts[2:4]:
                        light = None if parts[4] == "nan" else float(parts[4])
                        state.on_sample(int(parts[1]) / 1000, [float(parts[2]), float(parts[3])], light)
                    led = state.led_code()
                    if led != led_sent:   # LED du boîtier : R essai en cours, M fondu, O pas d'essai
                        ser.write(led.encode())
                        led_sent = led
        except Exception as exc:   # câble débranché : on réessaie
            print("Arduino :", exc)
            time.sleep(2)


def demo(state, speed=30):
    """shortcut: simulation grossière pour tester l'interface, pas un modèle physique."""
    t, t_int = 0.0, 28.0
    while True:
        t += 2 * speed
        melted = state.run and state.run.estimate().get("ice_pct", 100) <= 0
        target = 30.0 if melted else 15.0
        t_int += (target - t_int) * (1 - math.exp(-2 * speed / 900))
        state.on_sample(t, [28.0, t_int], 3000.0 if melted else 9000.0)
        time.sleep(2)


# ---------- Serveur web ----------

def make_handler(state):
    class Handler(SimpleHTTPRequestHandler):
        def __init__(self, *a, **k):
            super().__init__(*a, directory=str(WEB), **k)

        def translate_path(self, path):
            if path.startswith("/data/"):
                return str(DATA / Path(path).name)   # seulement les fichiers du dossier data
            return super().translate_path(path)

        def log_message(self, *a):
            pass

        def send_json(self, obj, code=200):
            body = json.dumps(obj).encode()
            self.send_response(code)
            self.send_header("Content-Type", "application/json")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        def do_GET(self):
            if self.path == "/api/state":
                return self.send_json(state.snapshot())
            super().do_GET()

        def do_POST(self):
            try:
                body = json.loads(self.rfile.read(int(self.headers.get("Content-Length", 0))) or "{}")
            except ValueError:
                return self.send_json({"error": "JSON invalide"}, 400)
            with state.lock:
                if self.path == "/api/config":
                    for key, value in body.items():
                        if key not in DEFAULTS:
                            return self.send_json({"error": f"champ inconnu : {key}"}, 400)
                        if key == "offsets":
                            if not (isinstance(value, list) and len(value) == 2):
                                return self.send_json({"error": "offsets : 2 nombres"}, 400)
                            value = [float(v or 0) for v in value]
                        elif value not in (None, ""):
                            value = float(value)
                        else:
                            value = None if DEFAULTS[key] is None else DEFAULTS[key]
                        state.cfg[key] = value
                    state.save_cfg()
                elif self.path == "/api/start":
                    mode = body.get("mode")
                    if mode not in ("calibration", "test"):
                        return self.send_json({"error": "mode : calibration ou test"}, 400)
                    state.run = Run(mode, state.cfg)
                elif self.path == "/api/melted" and state.run:
                    state.run.mark_melted()
                    state.save_cfg()
                elif self.path == "/api/stop":
                    state.run = None
                else:
                    return self.send_json({"error": "action inconnue"}, 404)
            self.send_json(state.snapshot())
    return Handler


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--port", help="port série de l'Arduino (ex. COM3, /dev/ttyACM0)")
    ap.add_argument("--demo", action="store_true", help="données simulées, sans Arduino")
    ap.add_argument("--http", type=int, default=8000)
    args = ap.parse_args()
    if not (args.port or args.demo):
        ap.error("donnez --port ou --demo")
    state = State("demo" if args.demo else args.port)
    target = (lambda: demo(state)) if args.demo else (lambda: read_serial(state, args.port))
    threading.Thread(target=target, daemon=True).start()
    print(f"Interface : http://localhost:{args.http}")
    ThreadingHTTPServer(("0.0.0.0", args.http), make_handler(state)).serve_forever()


if __name__ == "__main__":
    main()
