const $ = (id) => document.getElementById(id);
const deg = (v) => (v == null ? "–" : `${v.toFixed(1).replace(".", ",")} °C`);
const num = (v, d = 0) => (v == null ? "–" : v.toFixed(d).replace(".", ","));

function duration(s) {
  if (s == null) return "–";
  s = Math.round(s);
  const h = Math.floor(s / 3600), m = Math.floor((s % 3600) / 60), sec = s % 60;
  return h ? `${h} h ${String(m).padStart(2, "0")} min` : `${m} min ${String(sec).padStart(2, "0")} s`;
}
const clock = (date) => `${date.getHours()} h ${String(date.getMinutes()).padStart(2, "0")}`;

async function post(path, body = {}) {
  const res = await fetch(path, { method: "POST", headers: { "Content-Type": "application/json" }, body: JSON.stringify(body) });
  const data = await res.json();
  if (!res.ok) throw new Error(data.error || "Erreur du serveur");
  return data;
}

let chart;
function drawChart(run) {
  const est = run?.estimate || {};
  const rows = run?.history || [];
  const labels = rows.map((r) => (r[0] / 60).toFixed(1));
  const ice = rows.map((r) => (est.Q_J ? Math.max(0, 100 * (1 - (est.K_W_per_K * r[3]) / est.Q_J)) : null));
  const sets = [
    { label: "Glace restante (%)", data: ice, borderColor: "#3d8fc8", yAxisID: "pct", borderWidth: 3 },
    { label: "T intérieure (°C)", data: rows.map((r) => r[2]), borderColor: "#2f8f6b", yAxisID: "deg", borderWidth: 2 },
    { label: "Reflet du laser (% du départ)", data: rows.map((r) => (run.light_ref && r[4] != null ? (100 * r[4]) / run.light_ref : null)), borderColor: "#8a6fd1", yAxisID: "pct", borderWidth: 1.5 },
    { label: "T pièce (°C)", data: rows.map((r) => r[1]), borderColor: "#d9822b", yAxisID: "deg", borderWidth: 2, borderDash: [5, 4] },
  ];
  if (!window.Chart) return;
  if (!chart) {
    chart = new Chart($("chart"), {
      type: "line",
      data: { labels, datasets: sets.map((s) => ({ ...s, backgroundColor: s.borderColor, pointRadius: 0, tension: 0.25 })) },
      options: {
        animation: false, maintainAspectRatio: false, interaction: { mode: "index", intersect: false },
        scales: {
          x: { title: { display: true, text: "temps (min)" }, ticks: { maxTicksLimit: 10 } },
          pct: { position: "left", min: 0, max: 100, title: { display: true, text: "%" } },
          deg: { position: "right", title: { display: true, text: "°C" }, grid: { drawOnChartArea: false } },
        },
      },
    });
    return;
  }
  chart.data.labels = labels;
  sets.forEach((s, i) => (chart.data.datasets[i].data = s.data));
  chart.update();
}

function fillForm(cfg) {
  const form = $("cfg");
  for (const input of form.querySelectorAll("input")) {
    if (input === document.activeElement) continue;   // ne pas écraser ce qu'on tape
    const v = input.name.startsWith("off") ? cfg.offsets[+input.name.slice(3)] : cfg[input.name];
    input.value = v ?? "";
  }
}

function render(st) {
  const age = st.data_age_s;
  const link = $("link");
  if (age == null) { link.textContent = st.source === "demo" ? "Démo, en attente" : `En attente de l'Arduino (${st.source})`; link.className = "link"; }
  else if (age < 10) { link.textContent = `${st.source === "demo" ? "Démo" : "Arduino " + st.source}, mesure il y a ${Math.round(age)} s`; link.className = "link ok"; }
  else { link.textContent = `Plus de mesure depuis ${Math.round(age)} s, vérifiez le câble USB`; link.className = "link bad"; }

  const [tExt, tInt, light] = st.latest || [];
  $("t-ext").textContent = deg(tExt); $("t-int").textContent = deg(tInt);
  $("light").textContent = light == null ? "–" : num(light);

  const run = st.run, est = run?.estimate || {};
  const running = run && run.melted_s == null;
  $("btn-cal").disabled = $("btn-test").disabled = !!running;
  $("btn-stop").disabled = !run;
  $("btn-melted").disabled = !running;

  if (!run) {
    $("remaining").textContent = "–";
    $("end").textContent = "Démarrez un essai pour voir la prédiction.";
    $("pred0").textContent = ""; $("laser").textContent = "–";
    $("run-info").textContent = "Aucun essai en cours.";
  } else if (est.Q_J == null) {
    $("remaining").textContent = "–";
    $("end").textContent = "Entrez la masse (ou les dimensions) du glaçon et la température du congélateur dans les réglages.";
  } else if (run.melted_s != null) {
    $("remaining").textContent = "Fondu";
    $("end").textContent = `Fonte totale après ${duration(run.melted_s)}.`;
  } else {
    $("remaining").textContent = duration(est.remaining_s);
    if (est.remaining_s != null) {
      const end = new Date(Date.now() + est.remaining_s * 1000);
      $("end").textContent = est.remaining_s > 0
        ? `Fin prévue vers ${clock(end)}, à ±${duration(est.confidence_s)} près.`
        : "Le calcul prévoit la fonte totale : attendez le laser arbitre.";
    }
    $("pred0").textContent = est.prediction0_s ? `Prévision au départ : ${duration(est.prediction0_s)} au total.` : "Prévision au départ après 1 min de mesures.";
  }
  $("light-info").textContent = !run ? "" : run.light_ref == null ? "Mesure du reflet de départ (30 s)…"
    : `Écart au départ : ${num(run.light_change_pct, 0)} % (seuil ${num(st.cfg.laser_change_pct, 0)} %)`;
  if (run) {
    $("laser").textContent = run.melted_s == null ? "Glace présente" : "Fondu";
    $("run-info").textContent = `${run.mode === "calibration" ? "Étalonnage" : "Jour J"} en cours depuis ${duration(est.elapsed_s ?? 0)}.`;
    if (run.melted_s != null) $("run-info").textContent = `${run.mode === "calibration" ? "Étalonnage" : "Jour J"} terminé.`;
    $("csv").href = run.file; $("csv").hidden = false;
  } else $("csv").hidden = true;

  $("cube-ice").style.height = `${est.ice_pct ?? 100}%`;
  const cfg = st.cfg;
  $("r-k").textContent = `${num(est.K_W_per_K ?? cfg.K_cal ?? st.K_theory, 3)} W/K (${cfg.K_cal ? "étalonné" : "théorique"})`;
  $("r-q").textContent = est.Q_J ? `${num(est.Q_J)} J` : "–";
  $("r-e").textContent = est.received_J != null ? `${num(est.received_J)} J (${num(100 - est.ice_pct, 1)} %)` : "–";
  $("r-real").textContent = run?.melted_s != null ? duration(run.melted_s) : "–";
  $("r-err").textContent = run?.melted_s != null && est.prediction0_s
    ? `${num((100 * Math.abs(est.prediction0_s - run.melted_s)) / run.melted_s, 1)} % (objectif : 6 % ou moins)` : "–";

  $("mass-info").textContent = st.ice_mass_g
    ? `Masse utilisée : ${num(st.ice_mass_g, 1)} g${cfg.ice_mass_g ? " (pesée)" : " (estimée avec 0,917 × volume)"}.`
    : "Entrez la masse pesée, ou les 3 dimensions pour l'estimer.";
  $("k-info").textContent = `K théorique : ${num(st.K_theory, 3)} W/K. K étalonné : ${cfg.K_cal ? num(cfg.K_cal, 3) + " W/K" : "pas encore mesuré"}.`;
  $("btn-reset-k").disabled = !cfg.K_cal;

  fillForm(cfg);
  drawChart(run);
}

async function refresh() {
  try { render(await (await fetch("/api/state")).json()); }
  catch { $("link").textContent = "Serveur Python arrêté, relancez server/icebox.py"; $("link").className = "link bad"; }
}

async function act(path, body, confirmText) {
  if (confirmText && !confirm(confirmText)) return;
  try { render(await post(path, body)); $("cfg-msg").textContent = ""; }
  catch (e) { $("cfg-msg").textContent = e.message; }
}

$("btn-cal").onclick = () => act("/api/start", { mode: "calibration" });
$("btn-test").onclick = () => act("/api/start", { mode: "test" });
$("btn-stop").onclick = () => act("/api/stop", {}, "Arrêter l'essai ? Les mesures restent dans le fichier CSV.");
$("btn-melted").onclick = () => act("/api/melted", {}, "Marquer le glaçon comme entièrement fondu maintenant ?");
$("btn-reset-k").onclick = () => act("/api/config", { K_cal: null, cal_dT_mean: null, cal_Text_mean: null }, "Revenir au K théorique ?");

$("cfg").addEventListener("change", (e) => {
  const input = e.target;
  if (input.name.startsWith("off")) {
    const offsets = [0, 1].map((i) => $("cfg").elements[`off${i}`].value || 0);
    act("/api/config", { offsets });
  } else act("/api/config", { [input.name]: input.value });
});

refresh();
setInterval(refresh, 2000);
