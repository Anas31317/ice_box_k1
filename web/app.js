// Interface Ice Box K1, version Wi-Fi : la page est servie par l'UNO R4 WiFi.
// La carte mesure et enregistre seule ; la page lit son état chaque seconde
// et recalcule le modèle de Mateo à partir du journal de la carte.

// ===================== Constantes physiques =====================
const RHO = 917;        // masse volumique de la glace (kg/m3)
const LF = 334000;      // chaleur latente de fusion (J/kg)
const C_ICE = 2100;     // capacité thermique de la glace (J/kg/K)

// ===================== État =====================
let st = null;                  // dernier état lu sur la carte (/api/state)
let rows = [];                  // journal de la carte : [T_ext, T_int, laser] toutes les st.iv s
let lastIv = null;              // intervalle du journal (il double si la carte manque de place)
let ice = null;                 // glaçon + réglages de l'essai en cours (envoyés au départ)
let calRun = null;              // étalonnage en cours
const CAL_SAMPLES = 120;        // 120 mesures = 2 min
let lastEnd = 0;                // pour n'afficher l'alerte de fin qu'une fois
let autoFileDone = false;

const $ = id => document.getElementById(id);
const fr = (x, d = 1) => (x == null || isNaN(x)) ? '--' : x.toFixed(d);
const api = path => fetch(path, { cache: 'no-store' });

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

function formatDuration(s) {
  if (s == null || isNaN(s)) return '--';
  s = Math.max(0, Math.round(s));
  const h = Math.floor(s / 3600), m = Math.floor((s % 3600) / 60);
  return h > 0 ? `${h} h ${String(m).padStart(2, '0')} min` : `${m} min`;
}

// ===================== Modèle mathématique (Mateo) =====================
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

// Lit les réglages et calcule les valeurs utilisées par le modèle
function readParams() {
  const v = id => parseFloat($(id).value);
  // Glaçon pavé : L x l x h. Glaçon de frigo (tronc de pyramide) : formule du prismatoïde
  // V = h/6 x (grand rectangle + petit rectangle + 4 x rectangle du milieu)
  const L = v('pL') / 100, W = v('pW') / 100;
  const frustum = $('shapeFrustum').checked;
  const L2 = frustum ? v('pL2') / 100 : L, W2 = frustum ? v('pW2') / 100 : W;
  const perHeight = (L * W + L2 * W2 + 4 * ((L + L2) / 2) * ((W + W2) / 2)) / 6;   // m2
  let ht = v('pHt') / 100;
  const mKg = v('pM') / 1000 || 0;
  if (!(ht > 0) && mKg > 0) ht = mKg / RHO / perHeight;   // hauteur déduite de la masse pesée
  const V = perHeight * ht;                                  // m3
  const a0 = Math.cbrt(V);
  // Support : les faces contre le plexiglas ne reçoivent pas d'air
  const f = Math.max(0, 6 - v('pN')) / 6;
  // Boîte : surface moyenne des parois (entre l'intérieur et l'extérieur)
  const e = v('pE') / 1000;
  const BL = v('pBL') / 100, BW = v('pBW') / 100, BH = v('pBH') / 100;
  const area = (l, w, h) => 2 * (l * w + l * h + w * h);
  const A = (area(BL, BW, BH) + area(BL + 2 * e, BW + 2 * e, BH + 2 * e)) / 2;
  // Résistance de la boîte : air extérieur + paroi + air intérieur (en série)
  const Rb = 1 / (v('pHo') * A) + e / (v('pLam') * A) + 1 / (v('pHi') * A);
  return { a0, V, f, A, Rb, ht, m: mKg, Ti: v('pTi'), h: v('pH') };
}

// Affiche les valeurs calculées sous les réglages
function showDerived() {
  const p = readParams();
  const mass = p.m > 0 ? p.m * 1000 : RHO * p.V * 1000;
  const hTxt = !(parseFloat($('pHt').value) > 0) && p.ht > 0 ? `height ${fr(p.ht * 100, 2)} cm (from mass) · ` : '';
  $('dIce').textContent = `${hTxt}Volume ${fr(p.V * 1e6, 2)} cm³ · mass ${fr(mass, 1)} g ${p.m > 0 ? '(weighed)' : '(calculated)'} · equivalent cube side ${fr(p.a0 * 100, 2)} cm`;
  $('dF').textContent = `Exposed surface fraction f = ${fr(p.f, 2)} (${6 - $('pN').value} faces in the air)`;
  $('dBox').textContent = `Wall area A = ${fr(p.A, 3)} m² · R_box = ${fr(p.Rb, 2)} K/W`;
}
document.querySelectorAll('input').forEach(i => i.addEventListener('input', showDerived));

// ===================== Calcul de l'essai à partir du journal =====================
// Énergie reçue = somme de (T_ext - T_int) / R_box x intervalle, sur tout le journal
function computeRun() {
  if (!st || !st.run || !ice) return null;
  const p = readParams();
  let E = 0;
  const pts = [];
  for (let k = 0; k < rows.length; k++) {
    const [te, ti] = rows[k];
    const t = k * st.iv;
    if (k > 0) {
      const [pe, pi] = rows[k - 1];
      if (pe != null && pi != null) E += Math.max(0, pe - pi) / p.Rb * st.iv;
    }
    const frac = model(p, E, te ?? 25).frac;
    pts.push({ t, te, ti, frac, frac100: frac * 100 });
  }
  // Morceau entre la dernière ligne du journal et maintenant
  const tLast = (rows.length - 1) * st.iv;
  if (rows.length && st.te != null && st.ti != null && st.el > tLast)
    E += Math.max(0, st.te - st.ti) / p.Rb * (st.el - tLast);
  const res = model(p, E, st.te ?? (rows.length ? rows[rows.length - 1][0] : 25));
  return { E, res, pts, p };
}

// ===================== Affichage =====================
function showTemp(id, t) {
  $(id).textContent = t == null ? 'Sensor not connected' : fr(t) + ' °C';
  $(id).className = 'v' + (t == null ? ' fault' : '');
}

function showReferee(raw, received) {
  $('refRaw').textContent = raw ?? '--';
  if (raw == null || raw <= 2 || raw >= 1020) {
    $('refCard').className = 'card referee fault';
    $('refState').textContent = 'Photoresistor not connected';
  } else {
    $('refCard').className = 'card referee ' + (received ? 'melted' : 'present');
    $('refState').textContent = received ? 'Ice melted' : 'Ice present';
  }
  $('calLaser').textContent = 'Laser check (empty box should show “Ice melted”): ' + (received ? 'Ice melted ✓' : 'Ice present');
  $('calLaser').className = 'derived ' + (received ? 'ok' : '');
}

function render() {
  showTemp('vExt', st.te);
  showTemp('vInt', st.ti);
  $('vDiff').textContent = st.te != null && st.ti != null ? fr(st.te - st.ti) + ' °C' : '--';
  showReferee(st.laser, st.recu === 1);
  showCal();

  const running = st.run === 1;
  $('btnStart').disabled = running;
  $('iceCard').hidden = !running;
  $('result').hidden = !running || !ice;
  if (!running) {
    $('remaining').textContent = '--';
    $('endTime').textContent = 'Click “Start experiment” when the ice cube is in the box';
    $('elapsed').textContent = '--';
    $('vIce').textContent = '--';
    $('meltAlert').style.display = 'none';
    drawChart([]);
    return;
  }
  if (!ice) return;
  showIceSummary();
  const run = computeRun();
  $('elapsed').textContent = formatDuration(st.el);
  const pred0 = parseFloat(ice.pred0);
  let html = `Predicted at start: <b>${formatDuration(pred0)}</b>`;

  if (st.end === 1) {
    const by = st.by === 1 ? 'laser referee' : 'button';
    const endAt = new Date(+ice.epoch + st.el * 1000).toLocaleTimeString('en-GB', { hour: '2-digit', minute: '2-digit' });
    $('remaining').textContent = 'Melted';
    $('endTime').textContent = `Melting finished after ${formatDuration(st.el)} (at ${endAt})`;
    const err = (pred0 - st.el) / st.el * 100;
    html += `<br>Real melting time: <b>${formatDuration(st.el)}</b> (${by})` +
            `<br>Error: <b>${err > 0 ? '+' : ''}${fr(err, 1)} %</b> (${err > 0 ? 'model too slow' : 'model too fast'})`;
    if (st.by === 1) {
      $('meltAlert').textContent = `Ice cube melted: the laser reaches the sensor (referee) at ${endAt}, after ${formatDuration(st.el)}.`;
      $('meltAlert').style.display = 'block';
    }
    if (lastEnd === 0) {
      log(`--- ICE MELTED after ${formatDuration(st.el)} (${by}) ---`);
      lastEnd = 1;
      if (!autoFileDone) { autoFileDone = true; downloadFile(); }   // fichier téléchargé à la fin
    }
    $('vIce').textContent = '0 %';
  } else {
    lastEnd = 0;
    $('meltAlert').style.display = 'none';
    if (run) {
      $('remaining').textContent = formatDuration(run.res.tRest);
      if (run.res.tRest != null) {
        const end = new Date(Date.now() + run.res.tRest * 1000);
        $('endTime').textContent = 'Expected end around ' + end.toLocaleTimeString('en-GB', { hour: '2-digit', minute: '2-digit' });
      }
      $('vIce').textContent = Math.round(run.res.frac * 100) + ' %';
    }
  }
  $('result').innerHTML = html;
  drawChart(run ? run.pts : []);
}

// ===================== Courbe (dessinée à la main : pas d'Internet sur le Wi-Fi de la carte) =====================
function drawChart(pts) {
  const cv = $('chart'), box = cv.parentElement;
  const dpr = window.devicePixelRatio || 1;
  const W = box.clientWidth, H = box.clientHeight;
  cv.width = W * dpr; cv.height = H * dpr;
  cv.style.width = W + 'px'; cv.style.height = H + 'px';
  const g = cv.getContext('2d');
  g.setTransform(dpr, 0, 0, dpr, 0, 0);
  g.clearRect(0, 0, W, H);
  const L = 40, R = 40, T = 10, B = 26, w = W - L - R, h = H - T - B;
  const temps = pts.flatMap(p => [p.te, p.ti]).filter(x => x != null);
  const tMin = Math.floor(Math.min(15, ...temps) / 5) * 5, tMax = Math.ceil(Math.max(30, ...temps) / 5) * 5;
  const tEnd = Math.max(60, pts.length ? pts[pts.length - 1].t : 60);
  const X = t => L + t / tEnd * w, Yp = v => T + h - v / 100 * h, Yt = v => T + h - (v - tMin) / (tMax - tMin) * h;
  g.font = '11px system-ui, sans-serif'; g.fillStyle = '#888'; g.strokeStyle = '#eee'; g.lineWidth = 1;
  for (let i = 0; i <= 5; i++) {
    const y = T + h * i / 5;
    g.beginPath(); g.moveTo(L, y); g.lineTo(L + w, y); g.stroke();
    g.textAlign = 'right'; g.fillText(100 - i * 20 + '%', L - 6, y + 4);
    g.textAlign = 'left'; g.fillText(fr(tMax - (tMax - tMin) * i / 5, 0) + '°', L + w + 6, y + 4);
  }
  g.textAlign = 'center';
  for (let i = 0; i <= 4; i++) g.fillText(formatDuration(tEnd * i / 4), L + w * i / 4, H - 6);
  const line = (key, Y, color, dash) => {
    g.strokeStyle = color; g.lineWidth = 2.5; g.setLineDash(dash || []);
    g.beginPath(); let on = false;
    for (const p of pts) {
      const v = p[key];
      if (v == null) { on = false; continue; }
      on ? g.lineTo(X(p.t), Y(v)) : g.moveTo(X(p.t), Y(v)); on = true;
    }
    g.stroke(); g.setLineDash([]);
  };
  line('frac100', Yp, '#378ADD');
  line('ti', Yt, '#1D9E75');
  line('te', Yt, '#D85A30', [4, 4]);
}

// ===================== Lecture de la carte chaque seconde =====================
let busy = false;
async function poll() {
  if (busy) return;           // la carte répond à une requête à la fois
  busy = true;
  try {
    const r = await api('/api/state');
    st = await r.json();
    setStatus('Ice box connected', 'on');
    ice = st.q ? Object.fromEntries(new URLSearchParams(st.q)) : null;
    if (ice) applyIce(ice);
    // Nouvelles lignes du journal (ou tout le journal si l'intervalle a changé)
    if (st.iv !== lastIv || st.n < rows.length) { rows = []; lastIv = st.iv; }
    if (st.n > rows.length) {
      const txt = await (await api('/api/log?from=' + rows.length)).text();
      for (const l of txt.trim().split('\n')) {
        if (!l) continue;
        const [e, i, las] = l.split(',').map(Number);
        rows.push([e === -32768 ? null : e / 100, i === -32768 ? null : i / 100, las]);
      }
    }
    if (calRun) calibrationSample();
    render();
  } catch (e) {
    setStatus('Ice box not reachable: connect to Wi-Fi “IceBox-K1”', 'err');
  }
  busy = false;
}

// Remet dans les champs le glaçon et les réglages de l'essai (pour le modèle)
function applyIce(q) {
  for (const [id, v] of Object.entries(q)) {
    const el = $(id);
    if (el && el.tagName === 'INPUT' && el.type !== 'radio' && document.activeElement !== el) el.value = v;
  }
  $(q.shape === 'frustum' ? 'shapeFrustum' : 'shapeBox').checked = true;
  $('iceDialog').classList.toggle('frustum', q.shape === 'frustum');
}

// ===================== Boutons de l'expérience =====================
const ICE_IDS = ['pL', 'pW', 'pL2', 'pW2', 'pHt', 'pM', 'pTi'];
const SETTING_IDS = ['pN', 'pBL', 'pBW', 'pBH', 'pE', 'pLam', 'pHo', 'pHi', 'pH'];
const pos = id => parseFloat($(id).value) > 0;
const iceReady = () => pos('pL') && pos('pW') && (!$('shapeFrustum').checked || (pos('pL2') && pos('pW2')))
  && (pos('pHt') || pos('pM')) && !isNaN(parseFloat($('pTi').value));

function applyShape() {
  const f = $('shapeFrustum').checked;
  $('iceDialog').classList.toggle('frustum', f);
  $('lblL').textContent = f ? 'Big rectangle length (cm)' : 'Length (cm)';
  $('lblW').textContent = f ? 'Big rectangle width (cm)' : 'Width (cm)';
  $('dlgStart').disabled = !iceReady();
  showDerived();
}
['shapeBox', 'shapeFrustum'].forEach(id => $(id).addEventListener('change', applyShape));

$('btnStart').onclick = () => {
  ICE_IDS.forEach(id => $(id).value = '');
  applyShape();
  $('iceDialog').showModal();
  $('pL').focus();
};
ICE_IDS.forEach(id => $(id).addEventListener('input', () => $('dlgStart').disabled = !iceReady()));
$('dlgCancel').onclick = () => $('iceDialog').close();

$('dlgStart').onclick = async () => {
  if (!iceReady() || !st) return;
  const p = readParams();
  const pred0 = model(p, 0, st.te ?? 25).tRest;
  // Tout ce qu'il faut pour refaire le calcul plus tard est gardé par la carte
  const q = new URLSearchParams({ epoch: Date.now(), pred0: Math.round(pred0 ?? 0),
    shape: $('shapeFrustum').checked ? 'frustum' : 'box' });
  [...ICE_IDS, ...SETTING_IDS].forEach(id => q.set(id, $(id).value));
  $('iceDialog').close();
  await api('/api/start?' + q.toString());
  rows = []; autoFileDone = false; lastEnd = 0;
  log('--- Experiment started at ' + new Date().toLocaleTimeString('en-GB') + ' ---');
  poll();
};

$('btnEnd').onclick = async () => {
  if (!st || !st.run || st.end) return;
  if (!confirm('End the experiment now (button instead of the laser)?')) return;
  await api('/api/end'); poll();
};

$('btnReset').onclick = async () => {
  if (st && st.run && !confirm('Reset deletes this experiment from the ice box. Download the file first if needed. Reset now?')) return;
  await api('/api/reset');
  rows = []; ice = null;
  log('--- Reset ---');
  poll();
};

function showIceSummary() {
  const p = readParams(), i = ice;
  const mass = p.m > 0 ? fr(p.m * 1000, 1) + ' g (weighed)' : fr(RHO * p.V * 1000, 1) + ' g (calculated)';
  $('iceSummary').innerHTML =
    `<div><span>Size </span><b>${iceSizeText(i, p)}</b></div>` +
    `<div><span>Volume </span><b>${fr(p.V * 1e6, 1)} cm³</b></div>` +
    `<div><span>Mass </span><b>${mass}</b></div>` +
    `<div><span>Initial temperature </span><b>${i.pTi} °C</b></div>`;
}

function iceSizeText(i, p) {
  const h = i.pHt || fr(p.ht * 100, 2) + ' (from mass)';
  return i.shape === 'frustum'
    ? `big ${i.pL} × ${i.pW}, small ${i.pL2} × ${i.pW2}, height ${h} cm`
    : `${i.pL} × ${i.pW} × ${h} cm`;
}

// ===================== Étalonnage des capteurs =====================
// Les 2 capteurs dans le même air : on mesure 2 min (valeurs brutes de la carte),
// puis la carte corrige chacun vers la moyenne des deux et garde la correction.
function calibrationSample() {
  if (st.ter == null || st.tir == null) return;
  calRun.ext.push(st.ter); calRun.int.push(st.tir);
  const k = calRun.ext.length;
  const mean = a => a.reduce((x, y) => x + y, 0) / a.length;
  $('calStatus').className = 'derived';
  $('calStatus').textContent = `Calibrating… ${k}/${CAL_SAMPLES} s · room ${fr(mean(calRun.ext), 2)} °C · box ${fr(mean(calRun.int), 2)} °C`;
  if (k < CAL_SAMPLES) return;
  const mE = mean(calRun.ext), mI = mean(calRun.int), avg = (mE + mI) / 2;
  calRun = null;
  $('btnCal').disabled = false;
  api(`/api/cal?ext=${(avg - mE).toFixed(3)}&int=${(avg - mI).toFixed(3)}&diff=${(mE - mI).toFixed(3)}&at=${Math.round(Date.now() / 1000)}`);
  log(`--- Calibration done: difference before ${fr(mE - mI, 2)} °C ---`);
}

function showCal() {
  if (calRun) return;
  const c = st.cal;
  let txt, cls;
  if (!c.at) { txt = 'Not calibrated yet.'; cls = 'warn'; }
  else {
    const when = new Date(c.at * 1000).toLocaleString('en-GB', { day: '2-digit', month: '2-digit', hour: '2-digit', minute: '2-digit' });
    txt = `Calibrated ${when}: difference was ${fr(c.d, 2)} °C. Corrections: room ${c.e >= 0 ? '+' : ''}${fr(c.e, 2)} °C, box ${c.i >= 0 ? '+' : ''}${fr(c.i, 2)} °C.`;
    cls = 'ok';
  }
  ['calStatus', 'dlgCal'].forEach(id => { $(id).textContent = txt; $(id).className = 'derived ' + cls; });
  if (!c.at) $('dlgCal').textContent = 'Sensors not calibrated: see Settings & data > Sensor calibration.';
}

$('btnCal').onclick = () => {
  if (!st) { $('calStatus').textContent = 'Connect to the ice box Wi-Fi first.'; return; }
  if (st.run && !st.end) { log('Calibration is not possible during an experiment.'); return; }
  calRun = { ext: [], int: [] };
  $('btnCal').disabled = true;
  $('calStatus').className = 'derived';
  $('calStatus').textContent = 'Calibrating… keep both sensors in the same air.';
};
$('btnCalClear').onclick = () => {
  calRun = null; $('btnCal').disabled = false;
  api('/api/cal?ext=0&int=0&diff=&at=0');
  log('--- Calibration cleared ---');
};

// ===================== Fichier de l'essai =====================
// En tête : infos de l'essai (lignes #). Puis une ligne par entrée du journal de la carte.
function buildFile() {
  const n = (x, d = 3) => (x == null || isNaN(x)) ? '' : Number(x).toFixed(d).replace('.', ',');
  const i = ice, t0 = +i.epoch;
  const t = ms => new Date(ms).toLocaleString('en-GB');
  const run = computeRun();
  const ended = st.end === 1;
  const err = ended ? (+i.pred0 - st.el) / st.el * 100 : null;
  const meta = [
    ['group', 'K1'],
    ['started', t(t0)],
    ['ice_shape', i.shape === 'frustum' ? 'fridge ice cube (truncated pyramid)' : 'rectangular block'],
    ['ice_size_cm', iceSizeText(i, run.p)],
    ['ice_volume_cm3', n(run.p.V * 1e6, 2)],
    ['ice_mass_weighed_g', i.pM || 'not weighed'],
    ['ice_initial_temp_C', i.pTi],
    ['holder_faces_on_plexiglass', i.pN],
    ['box_inner_cm', `${i.pBL} x ${i.pBW} x ${i.pBH}`],
    ['wall_mm', i.pE], ['lambda_W_mK', i.pLam], ['h_out', i.pHo], ['h_in', i.pHi], ['h_g', i.pH],
    ['calibration_offsets_C', `room ${n(st.cal.e, 2)} / box ${n(st.cal.i, 2)}`],
    ['log_interval_s', st.iv],
    ['predicted_at_start_min', n(+i.pred0 / 60, 1)],
    ['ended', ended ? t(t0 + st.el * 1000) : 'not finished'],
    ['ended_by', ended ? (st.by === 1 ? 'laser referee' : 'button') : ''],
    ['real_duration_min', ended ? n(st.el / 60, 1) : ''],
    ['error_pct', n(err, 1)]
  ].map(([k, v]) => '# ' + k + ';' + v);
  const head = 'time;elapsed_s;T_room_C;T_box_C;dT_C;laser_raw;ice_pct_model';
  const lines = rows.map((r, k) => [t(t0 + k * st.iv * 1000), k * st.iv, n(r[0], 2), n(r[1], 2),
    r[0] != null && r[1] != null ? n(r[0] - r[1], 2) : '', r[2], n(run.pts[k] ? run.pts[k].frac * 100 : null, 1)].join(';'));
  return meta.join('\n') + '\n' + head + '\n' + lines.join('\n') + '\n';
}

function downloadFile() {
  if (!st || !st.run || !ice) { log('No experiment to download yet.'); return; }
  const d = new Date(+ice.epoch);
  const name = `icebox_K1_${d.toISOString().slice(0, 10)}_${String(d.getHours()).padStart(2, '0')}h${String(d.getMinutes()).padStart(2, '0')}.csv`;
  const a = document.createElement('a');
  a.href = URL.createObjectURL(new Blob([buildFile()], { type: 'text/csv' }));
  a.download = name;
  a.click();
  log('--- File downloaded: ' + name + ' ---');
}
$('btnFile').onclick = downloadFile;

// ===================== Onglets =====================
document.querySelectorAll('.tab').forEach(t => t.onclick = () => {
  document.querySelectorAll('.tab').forEach(x => x.classList.toggle('active', x === t));
  document.querySelectorAll('.page').forEach(pg => pg.classList.toggle('active', pg.id === t.dataset.page));
  if (st) render();
});

window.addEventListener('resize', () => st && render());
showDerived();
poll();
setInterval(poll, 1000);
