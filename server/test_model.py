"""Vérification rapide du modèle :  python server/test_model.py"""
import icebox as ib

cfg = {**ib.DEFAULTS, "ice_mass_g": 20.0, "freezer_C": -18.0}

# Conductance théorique de la boîte K1 (même valeur que le Google Sheet)
assert abs(ib.k_theory(cfg) - 0.364) < 0.002, ib.k_theory(cfg)

# Énergie : 20 g × (2,1 × 18 + 334) = 7436 J
assert abs(ib.energy_needed(cfg) - 7436) < 1

# Masse estimée par le volume si elle n'est pas pesée
assert abs(ib.ice_mass({**cfg, "ice_mass_g": None, "ice_L_cm": 3, "ice_W_cm": 3, "ice_H_cm": 2.4}) - 0.917 * 21.6) < 1e-9

# ΔT constant de 10 K pendant 600 s : ∫ΔT dt = 6000 K·s, temps restant cohérent
run = ib.Run("test", cfg)
for i in range(301):
    run.add(i * 2, 25.0, 15.0, 9000.0)
est = run.estimate()
assert abs(run.I - 6000) < 1e-6
K = ib.k_theory(cfg)
assert abs(est["remaining_s"] - (7436 - K * 6000) / (K * 10)) < 0.5
# Sans étalonnage, la prévision de départ vaut Q / (K × ΔT)
assert abs(run.pred0_s - 7436 / (K * 10)) < 0.5

# Étalonnage : K = Q / ∫ΔT dt
cal = ib.Run("calibration", dict(cfg))
for i in range(101):
    cal.add(i * 2, 25.0, 15.0, 9000.0)
cal.mark_melted()
assert abs(cal.cfg["K_cal"] - 7436 / 2000) < 1e-9 and cal.cfg["cal_dT_mean"] == 10

# Laser : le reflet chute de 70 % à t = 300 s, la fin est datée au début de la chute (après 20 s de confirmation)
las = ib.Run("calibration", dict(cfg))
for i in range(200):
    las.add(i * 2, 25.0, 15.0, 9000.0 if i * 2 < 300 else 2700.0)
assert las.light_ref == 9000.0 and las.melted_s == 300, las.melted_s
assert abs(las.cfg["K_cal"] - 7436 / 3000) < 1e-9

for f in (run.file, cal.file, las.file):
    f.unlink(missing_ok=True)
print("OK : toutes les vérifications passent")
