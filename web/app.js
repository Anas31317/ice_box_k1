// ===================== Constantes physiques =====================
const RHO = 917;        // masse volumique de la glace (kg/m3)
const LF = 334000;      // chaleur latente de fusion (J/kg)
const C_ICE = 2100;     // capacité thermique de la glace (J/kg/K)

// ===================== État =====================
let port = null, reader = null, demoTimer = null;
let lastSample = null;          // dernière mesure valide
let exp = null;                 // expérience en cours
const history = [];             // toutes les mesures (pour le CSV)
const MAX_POINTS = 3000;        // points gardés sur la courbe
let lastChartPush = 0;          // pour ne pas surcharger la courbe

const $ = id => document.getElementById(id);
const fr = (x, d = 1) => (x == null || isNaN(x)) ? '--' : x.toFixed(d).replace('.', ',');

// ===================== Courbe (2 axes : % à gauche, °C à droite) =====================
const chart = new Chart($('chart'), {
  type: 'line',
  data: { labels: [], datasets: [
    { label: 'Glace restante (%)', data: [], borderColor: '#378ADD', backgroundColor: '#378ADD', yAxisID: 'y', pointRadius: 0, borderWidth: 2.5, tension: 0.3 },
    { label: 'T intérieure (°C)', data: [], borderColor: '#1D9E75', backgroundColor: '#1D9E75', yAxisID: 'y1', pointRadius: 0, borderWidth: 2.5, tension: 0.3 },
    { label: 'T pièce (°C)', data: [], borderColor: '#D85A30', backgroundColor: '#D85A30', yAxisID: 'y1', pointRadius: 0, borderWidth: 2.5, borderDash: [4, 4], tension: 0.3 }
  ]},
  options: {
    responsive: true, maintainAspectRatio: false, animation: false,
    interaction: { mode: 'index', intersect: false },
    plugins: { legend: { labels: { color: '#444', boxWidth: 14 } } },
    scales: {
      x:  { ticks: { color: '#888', maxTicksLimit: 8 }, grid: { display: false } },
      y:  { min: 0, max: 100, position: 'left', ticks: { color: '#888' }, title: { display: true, text: '%', color: '#888' } },
      y1: { min: 0, max: 35, position: 'right', ticks: { color: '#888' }, grid: { display: false }, title: { display: true, text: '°C', color: '#888' } }
    }
  }
});

// ===================== Outils =====================
function log(line) {
  const el = $('log');
  el.textContent += line + '\n';
  const lines = el.textContent.split('\n');
  if (lines.length > 200) el.textContent = lines.slice(-200).join('\n');
  el.scrollTop = el.scrollHeight;
}

function setStatus(text, cls) {
  $('status').textContent = text;
  $('status').className = 'pill ' + (cls || '');
}

// Libellé de l'axe du temps : depuis le début de l'expérience, sinon heure
function timeLabel(now) {
  if (exp) {
    const s = Math.floor((now - exp.start) / 1000);
    const h = Math.floor(s / 3600), m = Math.floor((s % 3600) / 60);
    return h + 'h' + String(m).padStart(2, '0');
  }
  return new Date(now).toLocaleTimeString('fr-FR');
}

function formatDuration(s) {
  if (s == null || isNaN(s)) return '--';
  s = Math.max(0, Math.round(s));
  const h = Math.floor(s / 3600), m = Math.floor((s % 3600) / 60);
  return h > 0 ? `${h} h ${String(m).padStart(2, '0')} min` : `${m} min`;
}

// ===================== Lecture d'une ligne de l'Arduino =====================
// Format attendu : T_ext:30.12,T_int:29.87,Ecart:0.25
function parseLine(line) {
  line = line.trim();
  if (!line) return;
  log(line);
  const vals = {};
  for (const part of line.split(',')) {
    const [k, v] = part.split(':');
    if (k && v !== undefined) vals[k.trim()] = parseFloat(v);
  }
  if (!('T_ext' in vals) || !('T_int' in vals)) return;   // ligne non reconnue
  if (isNaN(vals.T_ext) || isNaN(vals.T_int)) return;     // mesure ratée (nan)
  handleSample(vals.T_ext, vals.T_int);
}

// ===================== Traitement d'une mesure =====================
function handleSample(tExt, tInt) {
  const now = Date.now();
  const dt = lastSample ? (now - lastSample.t) / 1000 : 0;   // secondes depuis la mesure précédente
  lastSample = { t: now, tExt, tInt };

  const p = readParams();
  const Q = Math.max(0, tExt - tInt) / p.Rb;                // chaleur qui entre dans la boîte (W)

  $('vExt').textContent = fr(tExt) + ' °C';
  $('vInt').textContent = fr(tInt) + ' °C';

  // Modèle de fonte (si l'expérience a démarré)
  let res = null;
  if (exp && !exp.ended) {
    if (dt > 0 && dt < 60) exp.Erecue += Q * dt;             // énergie reçue par le glaçon (J)
    res = model(p, exp.Erecue, tExt);
    showPrediction(res);
  }

  // Courbe : un point toutes les 5 s pour rester fluide sur une longue expérience
  if (now - lastChartPush >= 5000 || chart.data.labels.length === 0) {
    lastChartPush = now;
    chart.data.labels.push(timeLabel(now));
    chart.data.datasets[0].data.push(res ? res.frac * 100 : null);
    chart.data.datasets[1].data.push(tInt);
    chart.data.datasets[2].data.push(tExt);
    if (chart.data.labels.length > MAX_POINTS) {
      chart.data.labels.shift();
      chart.data.datasets.forEach(d => d.data.shift());
    }
    chart.update('none');
  }

  history.push({
    time: new Date(now).toISOString(), tExt, tInt, Q,
    Erecue: exp ? exp.Erecue : '', a_mm: res ? res.a * 1000 : '',
    glace_pct: res ? res.frac * 100 : '', tRest_min: res && res.tRest != null ? res.tRest / 60 : ''
  });
}

// ===================== Modèle mathématique =====================
// E_tot = m * L_eff   (m pesée, ou m = rho * a0^3)
// a = a0 * ((E_tot - E_recue) / E_tot)^(1/3)
// t_restant = (rho * L_eff / T_ext) * (R_boite * a^3 + a / (2 f h_g))
function model(p, Erecue, tExt) {
  const Leff = LF + C_ICE * Math.max(0, -p.Ti);
  const masse = p.m > 0 ? p.m : RHO * Math.pow(p.a0, 3);    // masse pesée, sinon calculée (kg)
  const Etot = masse * Leff;
  const frac = Math.max(0, (Etot - Erecue) / Etot);          // fraction de glace restante
  const a = p.a0 * Math.cbrt(frac);                          // côté actuel du glaçon (m)
  const tRest = tExt > 0.5 ? (RHO * Leff / tExt) * (p.Rb * Math.pow(a, 3) + a / (2 * p.f * p.h)) : null;
  return { tRest, a, frac };
}

function readParams() {
  return {
    a0: parseFloat($('pA0').value) / 100,     // cm -> m
    m:  parseFloat($('pM').value) / 1000 || 0, // g -> kg (0 si vide)
    Ti: parseFloat($('pTi').value),
    Rb: parseFloat($('pRb').value),
    h:  parseFloat($('pH').value),
    f:  parseFloat($('pF').value)
  };
}

function showPrediction(res) {
  $('remaining').textContent = formatDuration(res.tRest);
  if (res.tRest != null) {
    const end = new Date(Date.now() + res.tRest * 1000);
    $('endTime').textContent = 'Fin prévue vers ' + end.toLocaleTimeString('fr-FR', { hour: '2-digit', minute: '2-digit' }).replace(':', ' h ');
  }
  $('vIce').textContent = Math.round(res.frac * 100) + ' %';
}

// ===================== Boutons de l'expérience =====================
$('btnStart').onclick = () => {
  exp = { start: Date.now(), Erecue: 0, ended: false };
  chart.data.labels = [];
  chart.data.datasets.forEach(d => d.data = []);
  chart.update('none');
  lastChartPush = 0;
  log('--- Expérience démarrée à ' + new Date().toLocaleTimeString('fr-FR') + ' ---');
  if (lastSample) showPrediction(model(readParams(), 0, lastSample.tExt));
  else $('endTime').textContent = 'En attente des mesures…';
};

$('btnEnd').onclick = () => {
  if (!exp) return;
  exp.ended = true;
  const dur = (Date.now() - exp.start) / 1000;
  $('remaining').textContent = 'Fondu';
  $('endTime').textContent = 'Fonte terminée après ' + formatDuration(dur);
  log('--- Fonte terminée après ' + formatDuration(dur) + ' ---');
};

$('btnReset').onclick = () => {
  exp = null;
  history.length = 0;
  chart.data.labels = [];
  chart.data.datasets.forEach(d => d.data = []);
  chart.update('none');
  $('remaining').textContent = '--';
  $('endTime').textContent = "Clique sur « Démarrer l'expérience » quand le glaçon est dans la boîte";
  $('vIce').textContent = '--';
  log('--- Réinitialisé ---');
};

$('btnCsv').onclick = () => {
  if (!history.length) return;
  const head = 'heure;T_ext;T_int;Q_W;E_recue_J;cote_mm;glace_pct;temps_restant_min';
  const rows = history.map(r => [r.time, r.tExt, r.tInt, r.Q, r.Erecue, r.a_mm, r.glace_pct, r.tRest_min]
    .map(v => typeof v === 'number' ? v.toFixed(3).replace('.', ',') : v).join(';'));
  const blob = new Blob([head + '\n' + rows.join('\n')], { type: 'text/csv' });
  const a = document.createElement('a');
  a.href = URL.createObjectURL(blob);
  a.download = 'icebox-mesures.csv';
  a.click();
};

// ===================== Connexion à l'Arduino (Web Serial) =====================
if (!('serial' in navigator)) {
  $('unsupported').style.display = 'block';
  $('btnConnect').disabled = true;
}

$('btnConnect').onclick = async () => {
  if (port) { await disconnect(); return; }
  try {
    stopDemo();
    port = await navigator.serial.requestPort();      // fenêtre de choix du port COM
    await port.open({ baudRate: 9600 });
    setStatus('Arduino connecté', 'on');
    $('btnConnect').textContent = 'Déconnecter';
    log('--- Connecté ---');
    readLoop();
  } catch (e) {
    port = null;
    setStatus('Erreur de connexion', 'err');
    log("Erreur : " + e.message + " (port déjà utilisé par l'IDE Arduino ?)");
  }
};

async function readLoop() {
  const decoder = new TextDecoderStream();
  const closed = port.readable.pipeTo(decoder.writable).catch(() => {});
  reader = decoder.readable.getReader();
  let buffer = '';
  try {
    while (true) {
      const { value, done } = await reader.read();
      if (done) break;
      buffer += value;
      const lines = buffer.split('\n');
      buffer = lines.pop();                  // garde la ligne incomplète pour la suite
      lines.forEach(parseLine);
    }
  } catch (e) {
    log('Lecture interrompue : ' + e.message);
  }
  await closed;
}

async function disconnect() {
  try { if (reader) await reader.cancel(); } catch (e) {}
  try { if (port) await port.close(); } catch (e) {}
  port = null; reader = null;
  setStatus('Déconnecté');
  $('btnConnect').textContent = "Connecter l'Arduino";
  log('--- Déconnecté ---');
}

// ===================== Mode démo (sans Arduino) =====================
function stopDemo() {
  if (demoTimer) { clearInterval(demoTimer); demoTimer = null; $('btnDemo').textContent = 'Mode démo'; }
}

$('btnDemo').onclick = () => {
  if (demoTimer) { stopDemo(); setStatus('Déconnecté'); return; }
  if (port) return;
  let tInt = 29, k = 0;
  setStatus('Mode démo', 'demo');
  $('btnDemo').textContent = 'Arrêter la démo';
  demoTimer = setInterval(() => {
    k++;
    const tExt = 29 + 0.15 * Math.sin(k / 40) + (Math.random() - 0.5) * 0.1;
    tInt += (16 - tInt) * 0.01;               // la boîte se refroidit vers ~16 °C
    const ti = tInt + (Math.random() - 0.5) * 0.1;
    parseLine(`T_ext:${tExt.toFixed(2)},T_int:${ti.toFixed(2)},Ecart:${(tExt - ti).toFixed(2)}`);
  }, 1000);
};
