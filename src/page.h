// Fichier généré par tools/build_page.py depuis web/ : modifier web/, pas ce fichier.
#pragma once
const char PAGE[] = R"=====(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Icebox · Group K1</title>
<style>
:root {
  --bg: #ffffff; --soft: #f3f3f3; --border: #e3e3e3; --text: #1f1f1f; --muted: #6b6b6b;
  --blue: #378ADD; --green: #1D9E75; --orange: #D85A30;
  --ok-bg: #e3f4e6; --ok: #2f7d32; --warn-bg: #faeeda; --warn: #854F0B; --bad: #c62828;
}
* { box-sizing: border-box; }
body { margin: 0; font-family: system-ui, -apple-system, "Segoe UI", Roboto, sans-serif; background: var(--bg); color: var(--text); }
.wrap { max-width: 980px; margin: 0 auto; padding: 24px 20px 40px; }

/* En-tête */
header { display: flex; flex-wrap: wrap; gap: 12px; align-items: center; justify-content: space-between; margin-bottom: 16px; }
.title { display: flex; align-items: center; gap: 10px; font-size: 19px; font-weight: 600; }
.title svg { color: var(--blue); }
.pill { font-size: 13px; padding: 5px 12px; border-radius: 8px; background: var(--soft); color: var(--muted); }
.pill.on { background: var(--ok-bg); color: var(--ok); }
.pill.demo { background: var(--warn-bg); color: var(--warn); }
.pill.err { background: #fdecea; color: var(--bad); }

/* Onglets */
.tabs { display: flex; gap: 4px; border-bottom: 1px solid var(--border); margin-bottom: 16px; }
.tab { border: none; border-bottom: 2px solid transparent; border-radius: 0; background: none; padding: 10px 14px; color: var(--muted); }
.tab:hover { background: none; color: var(--text); }
.tab.active { color: var(--text); border-bottom-color: var(--text); font-weight: 600; }
.page { display: none; }
.page.active { display: block; }

/* Cartes */
.card { background: var(--bg); border: 1px solid var(--border); border-radius: 14px; padding: 20px 24px; }
.label { color: var(--muted); font-size: 14px; }
.sub { color: var(--muted); font-size: 15px; }
h2 { font-size: 15px; font-weight: 600; margin: 0 0 12px; }
h2.mt { margin-top: 20px; }

.top { display: grid; grid-template-columns: 2fr 1fr; gap: 14px; margin-bottom: 14px; }
.hero { text-align: center; padding: 26px 24px; }
.hero .big { font-size: 52px; font-weight: 600; margin: 2px 0 4px; font-variant-numeric: tabular-nums; }
.elapsed { color: var(--muted); font-size: 14px; margin: 8px 0 16px; font-variant-numeric: tabular-nums; }

/* Arbitre */
.referee { display: flex; flex-direction: column; gap: 10px; }
.ref-state { font-size: 22px; font-weight: 600; }
.ref-raw { color: var(--muted); font-size: 13px; margin-top: auto; font-variant-numeric: tabular-nums; }
.referee.present { border-color: var(--blue); }
.referee.present .ref-state { color: var(--blue); }
.referee.melted { border-color: var(--green); background: var(--ok-bg); }
.referee.melted .ref-state { color: var(--ok); }
.referee.fault { border-color: var(--warn); background: var(--warn-bg); }
.referee.fault .ref-state { color: var(--warn); }
.metric .v.fault { font-size: 18px; color: var(--warn); }

/* Mesures */
.grid { display: grid; grid-template-columns: repeat(4, 1fr); gap: 14px; margin-bottom: 14px; }
.metric { background: var(--soft); border-radius: 10px; padding: 16px 20px; }
.metric .k { color: var(--muted); font-size: 14px; }
.metric .v { font-size: 26px; font-weight: 600; margin-top: 6px; font-variant-numeric: tabular-nums; }

.legend { float: right; font-size: 12px; }
.legend i { display: inline-block; width: 10px; height: 10px; border-radius: 2px; margin: 0 4px 0 12px; vertical-align: -1px; }
.chart-title { font-size: 14px; color: var(--muted); margin-bottom: 10px; }
.chart-box { position: relative; height: 300px; }

/* Page réglages */
.row { display: grid; grid-template-columns: 1fr 1fr; gap: 14px; }
.params { display: grid; grid-template-columns: 1fr 100px; gap: 8px 12px; align-items: center; font-size: 14px; }
.params label { color: var(--muted); }
.params input { width: 100%; padding: 6px 8px; border-radius: 6px; border: 1px solid #cfcfcf; font: inherit; }
.log { font-family: ui-monospace, Consolas, monospace; font-size: 12px; color: var(--muted); height: 260px; overflow-y: auto;
       background: var(--soft); border-radius: 8px; padding: 8px 10px; white-space: pre-wrap; }
.icecard, .calcard { margin-bottom: 14px; }
.calbar { height: 8px; border-radius: 4px; background: var(--soft); margin-top: 12px; overflow: hidden; }
.calbar i { display: block; height: 100%; width: 0; background: var(--blue); transition: width .9s linear; }
.shape { display: flex; flex-direction: column; gap: 6px; margin-bottom: 14px; font-size: 14px; }
.shape label { display: flex; gap: 8px; align-items: center; cursor: pointer; }
.frustum-only { display: none !important; }
dialog.frustum .frustum-only { display: flex !important; }
.ice-inputs { display: grid; grid-template-columns: repeat(4, minmax(0, 1fr)); gap: 12px; }
.ice-inputs label { display: flex; flex-direction: column; gap: 4px; font-size: 13px; color: var(--muted); }
.ice-inputs input { width: 100%; min-width: 0; padding: 6px 8px; border-radius: 6px; border: 1px solid #cfcfcf; font: inherit; color: var(--text); }
.ice-summary { display: flex; flex-wrap: wrap; gap: 8px 28px; font-size: 15px; }
.ice-summary span { color: var(--muted); }
.ice-summary b { font-weight: 600; font-variant-numeric: tabular-nums; }
dialog { border: none; border-radius: 14px; padding: 24px; width: min(760px, 92vw); box-shadow: 0 10px 40px rgba(0,0,0,.25); }
dialog::backdrop { background: rgba(0,0,0,.35); }
dialog .note { margin-bottom: 16px; }
.btns.right { justify-content: flex-end; }
.link { font-size: 13px; align-self: center; color: var(--blue); }
.btns.inline { display: inline-flex; margin-left: 12px; vertical-align: middle; }
.result { display: inline-block; text-align: left; background: var(--soft); border-radius: 10px; padding: 10px 16px; margin: 0 0 16px; font-size: 14px; line-height: 1.7; font-variant-numeric: tabular-nums; }
.result b { font-weight: 600; }
.derived { font-size: 13px; color: var(--text); background: var(--soft); border-radius: 6px; padding: 6px 10px; margin-top: 8px; font-variant-numeric: tabular-nums; }
.note.intro { margin: 0 0 12px; }
.derived.warn { background: var(--warn-bg); color: var(--warn); }
.derived.ok { background: var(--ok-bg); color: var(--ok); }
.note { font-size: 13px; color: var(--muted); margin-top: 10px; line-height: 1.5; }

/* Boutons */
.btns { display: flex; flex-wrap: wrap; gap: 8px; }
.btns.center { justify-content: center; }
button { font: inherit; font-size: 14px; padding: 8px 14px; border-radius: 8px; border: 1px solid #cfcfcf;
         background: #fff; color: var(--text); cursor: pointer; }
button:hover { background: var(--soft); }
button.primary { background: var(--text); border-color: var(--text); color: #fff; }
button.primary:hover { background: #3c3c3c; }
button:disabled { opacity: .5; cursor: not-allowed; }
button:focus-visible { outline: 2px solid var(--blue); outline-offset: 2px; }

/* Alertes */
.alert { border-radius: 10px; padding: 12px 16px; margin-bottom: 14px; display: none; }
.alert.warn { background: var(--warn-bg); color: var(--warn); }
.alert.cand { background: var(--warn-bg); color: var(--warn); border: 1px solid var(--warn); font-weight: 600; }
.alert.cand .btns { margin-top: 10px; display: flex; gap: 8px; flex-wrap: wrap; }
.alert.melted { background: var(--ok-bg); color: var(--ok); font-weight: 600; font-size: 16px; border: 1px solid var(--ok); }

@media (max-width: 760px) {
  .top, .row { grid-template-columns: 1fr; }
  .grid, .ice-inputs { grid-template-columns: 1fr 1fr; }
  .hero .big { font-size: 40px; }
}

.sub.bad { color: #b3261e; font-weight: 600; }
.sendopt { display: block; margin: 10px 0; font-size: 0.92em; }
</style>
</head>
<body>
<div class="wrap">

  <!-- En-tête : connexion -->
  <header>
    <div class="title">
      <svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M12 2v20M5 6l7 4 7-4M5 18l7-4 7 4M3 12h18"/></svg>
      Icebox · Group K1
    </div>
    <div class="btns">
      <span id="status" class="pill">Connecting…</span>
    </div>
  </header>

  
  <!-- Alerte de l'arbitre : apparaît quand le laser touche la photorésistance -->
  <div id="meltAlert" class="alert melted"></div>
  <!-- Proposition de fin : le laser passe, l'utilisateur confirme ou continue -->
  <div id="candAlert" class="alert cand">
    <div id="candText"></div>
    <div class="btns"><button id="btnCandYes" class="primary">Yes, melted</button><button id="btnCandNo">No, keep measuring</button></div>
  </div>


  <!-- Onglets -->
  <nav class="tabs">
    <button class="tab active" data-page="pageRun">Experiment</button>
    <button class="tab" data-page="pageSetup">Settings &amp; data</button>
  </nav>

  <!-- ===================== Page 1 : expérience ===================== -->
  <main id="pageRun" class="page active">

    <div class="top">
      <!-- Prévision du modèle -->
      <section class="card hero">
        <div class="label">Estimated time remaining (model)</div>
        <div class="big" id="remaining">--</div>
        <div class="sub" id="endTime">Click “Start experiment” when the ice cube is in the box</div>
        <div class="elapsed">Elapsed: <span id="elapsed">--</span></div>
        <div class="sub" id="sendInfo"></div>
        <div class="result" id="result" hidden></div>
        <div class="btns center">
          <button id="btnStart" class="primary">Start experiment</button>
          <button id="btnEnd">Melting finished</button>
          <button id="btnReset">Reset</button>
          <button id="btnFile">Download experiment file</button>
        </div>
      </section>

      <!-- Arbitre : laser + photorésistance -->
      <section class="card referee" id="refCard">
        <div class="label">Referee (laser)</div>
        <div class="ref-state" id="refState">Waiting for Arduino</div>
        <div class="ref-raw">Sensor value: <span id="refRaw">--</span></div>
      </section>
    </div>

    <!-- Étalonnage des capteurs : fait par la carte, la page peut être fermée -->
    <section class="card calcard" id="calCard">
      <h2>Sensor calibration</h2>
      <div class="note intro">Open the box with no ice inside and wait at least 20 minutes so the air inside and outside is the same. Then press Calibrate: the board averages both sensors for 3 minutes and corrects them to read the same.</div>
      <div class="btns">
        <button id="btnCal" class="primary">Calibrate (3 min)</button>
        <button id="btnCalClear">Clear calibration</button>
      </div>
      <div class="calbar" id="calBarBox" hidden><i id="calBar"></i></div>
      <div class="derived" id="calStatus">--</div>
      <div class="derived" id="calLaser">Laser check (empty box should show “Ice melted”): --</div>
    </section>

    <!-- Glaçon de l'essai en cours : affiché une fois l'essai lancé -->
    <section class="card icecard" id="iceCard" hidden>
      <h2>Ice cube of this experiment</h2>
      <div class="ice-summary" id="iceSummary"></div>
      <div class="note" id="journalInfo"></div>
    </section>

    <!-- Mesures -->
    <div class="grid">
      <div class="metric"><div class="k">Room</div><div class="v" id="vExt">--</div></div>
      <div class="metric"><div class="k">Inside box</div><div class="v" id="vInt">--</div></div>
      <div class="metric"><div class="k">Difference</div><div class="v" id="vDiff">--</div></div>
      <div class="metric"><div class="k">Ice remaining (model)</div><div class="v" id="vIce">--</div></div>
    </div>

    <!-- Courbes -->
    <section class="card">
      <div class="chart-title">Estimated ice remaining (%) and temperatures
        <span class="legend"><i style="background:#378ADD"></i>Ice remaining <i style="background:#1D9E75"></i>T inside <i style="background:#D85A30"></i>T room</span></div>
      <div class="chart-box"><canvas id="chart"></canvas></div>
    </section>
  </main>

  <!-- ===================== Page 2 : réglages et données ===================== -->
  <main id="pageSetup" class="page">
    <div class="row">
      <section class="card">
        <h2>Ice holder</h2>
        <div class="params">
          <label for="pN">Faces touching the plexiglass corner</label><input id="pN" type="number" step="1" min="0" max="5" value="3">
        </div>
        <div class="derived" id="dF">--</div>

        <h2 class="mt">Box (MDF)</h2>
        <div class="params">
          <label for="pBL">Inner length (cm)</label><input id="pBL" type="number" step="0.1" value="12.6">
          <label for="pBW">Inner width (cm)</label><input id="pBW" type="number" step="0.1" value="12.6">
          <label for="pBH">Inner height (cm)</label><input id="pBH" type="number" step="0.1" value="14.8">
          <label for="pE">Wall thickness (mm)</label><input id="pE" type="number" step="0.5" value="8">
          <label for="pLam">Thermal conductivity λ (W/m·K)</label><input id="pLam" type="number" step="0.01" value="0.13">
          <label for="pHo">Outside air h_out (W/m²K)</label><input id="pHo" type="number" step="0.5" value="8">
          <label for="pHi">Inside air h_in (W/m²K)</label><input id="pHi" type="number" step="0.5" value="7">
        </div>
        <div class="derived" id="dBox">--</div>

        <h2 class="mt">Air to ice</h2>
        <div class="params">
          <label for="pH">Heat transfer coefficient h_g (W/m²K)</label><input id="pH" type="number" step="0.1" value="39">
        </div>
        <div class="params">
          <label for="pK">Box leak factor (heat entering more than the walls alone)</label><input id="pK" type="number" step="0.05" min="0.1" value="1.64">
        </div>
        <div class="note">Values fitted on the tests of 16 Dec (85 g cube, real melting 271, 278 and 268 min). They set the prediction at the start (about 4 h 33) and the ice % shown. The displayed remaining time follows that start prediction minus the elapsed time (never below 5 min until the laser confirms), because the live heat balance varied by about 15 % between runs.</div>
        <div class="params">
          <label for="pLive">Live heat-balance correction (experimental)</label><input id="pLive" type="checkbox">
        </div>
      </section>

      <section class="card">
        <h2>Events</h2>
        <div class="log" id="log"></div>
        <h2 class="mt">Backup</h2>
        <div class="note intro">While an experiment runs and this page is open, a copy is kept on this device. If the board is unplugged or reset, download the file from here. Never unplug the board before you have a file with measurement lines.</div>
        <div class="btns">
          <button id="btnBackup">Download backup file</button>
          <a class="link" href="/api/log?from=0" target="_blank">Raw journal of the board (text)</a>
        </div>
        <div class="derived" id="backupInfo">--</div>

        <div class="note">The ice box records on its own: you can close this page and open http://192.168.4.1 again later, nothing is lost while the board stays powered.</div>

      </section>
    </div>
  </main>

</div>
<!-- Fenêtre ouverte par « Start experiment » : glaçon de cet essai -->
<dialog id="iceDialog">
  <h2>New experiment: ice cube</h2>
  <div class="shape">
    <label><input type="radio" name="shape" id="shapeBox" value="box" checked> Cube / rectangular block</label>
    <label><input type="radio" name="shape" id="shapeFrustum" value="frustum"> Fridge ice cube (big rectangle at the bottom, small one on top)</label>
  </div>
  <div class="ice-inputs">
    <label><span id="lblL">Length (cm)</span><input id="pL" type="number" step="0.1" min="0"></label>
    <label><span id="lblW">Width (cm)</span><input id="pW" type="number" step="0.1" min="0"></label>
    <label class="frustum-only">Small rectangle length (cm)<input id="pL2" type="number" step="0.1" min="0"></label>
    <label class="frustum-only">Small rectangle width (cm)<input id="pW2" type="number" step="0.1" min="0"></label>
    <label>Height (cm)<input id="pHt" type="number" step="0.1" min="0" placeholder="empty = from mass"></label>
    <label>Weighed mass (g)<input id="pM" type="number" step="0.1" min="0" placeholder="empty = calculated"></label>
    <label>Initial temperature (°C)<input id="pTi" type="number" step="1"></label>
  </div>
  <div class="derived" id="dIce">--</div>
  <div class="derived" id="dlgCal">--</div>
  <label class="sendopt"><input type="checkbox" id="pSend"> Send the estimate to the ICAM server every minute (tick only for the official run)</label>
  <div class="note">Measure this ice cube just before putting it in the box. Sizes and temperature are required. Height can stay empty if the mass is weighed.</div>
  <div class="btns right">
    <button id="dlgCancel" type="button">Cancel</button>
    <button id="dlgStart" class="primary" type="button" disabled>Start experiment</button>
  </div>
</dialog>

<script>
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
// Estimation affichée et envoyée : par défaut ANCRÉE sur la prévision de départ (durée totale constante,
// restant = prévision de départ - temps écoulé, jamais moins de 5 min tant que le laser n'a pas confirmé).
// Mesuré sur 3 essais du même glaçon de 85 g : 271, 278 et 268 min, très reproductible, alors que le bilan de chaleur
// (température pièce - boîte) varie d'environ 15 % d'un essai à l'autre : la correction en direct a fait dériver
// l'estimation de 268 à plus de 400 min dans l'essai du 16/12 au soir. Elle reste disponible (case « live correction »).
const ANCHOR_MIN_REST = 300;      // s
function anchoredRest(pred0, t) {
  return Math.max(ANCHOR_MIN_REST, pred0 - t);
}
const useLive = () => !!$('pLive') && $('pLive').checked;

// Fin de prévision (correction en direct, optionnelle) : le calcul géométrique seul dérive (il suppose le même flux jusqu'au bout).
// Au bout de 25 à 60 min on le mélange avec : énergie restante / puissance réellement mesurée
// (moyenne des 10 dernières min), x un coefficient c (1,1 à 1,8) car la puissance baisse quand la glace rétrécit.
// Réglé sur l'essai du 16/12 (vraie durée 4 h 38) : erreur moyenne de la prévision environ 5 min.
function model(p, Erecue, tExt, Pn = null, t = 0) {
  const Leff = LF + C_ICE * Math.max(0, -p.Ti);
  const masse = p.m > 0 ? p.m : RHO * Math.pow(p.a0, 3);    // masse pesée, sinon calculée (kg)
  const Etot = masse * Leff;
  const frac = Math.max(0, (Etot - Erecue) / Etot);          // fraction de glace restante
  const a = p.a0 * Math.cbrt(frac);                          // côté actuel du glaçon (m)
  const geo = tExt > 0.5 ? (RHO * Leff / tExt) * (p.Rb * Math.pow(a, 3) + a / (2 * p.f * p.h)) : null;
  let tRest = geo;
  if (geo != null && Pn != null) {
    const w = Math.min(1, Math.max(0, (t / 60 - 25) / 35));
    if (w > 0) {
      const c = 1.1 + 0.7 * Math.min(1, frac / 0.25);
      const mesure = c * Math.max(0, Etot - Erecue) / Math.max(Pn, 0.2);
      tRest = w * mesure + (1 - w) * geo;
    }
  }
  // Jamais moins d'1 min : 0 est réservé à la fin confirmée (laser + réponse)
  if (tRest != null) tRest = Math.max(60, tRest);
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
  const RbCalc = 1 / (v('pHo') * A) + e / (v('pLam') * A) + 1 / (v('pHi') * A);
  // Facteur de fuite : la chaleur entre aussi par le trou du couvercle, les joints, etc. (ajusté sur l'essai du 16/12)
  const k = v('pK') > 0 ? v('pK') : 1;
  const Rb = RbCalc / k;
  return { a0, V, f, A, Rb, RbCalc, k, ht, m: mKg, Ti: v('pTi'), h: v('pH') };
}

// Affiche les valeurs calculées sous les réglages
function showDerived() {
  const p = readParams();
  const mass = p.m > 0 ? p.m * 1000 : RHO * p.V * 1000;
  const hTxt = !(parseFloat($('pHt').value) > 0) && p.ht > 0 ? `height ${fr(p.ht * 100, 2)} cm (from mass) · ` : '';
  $('dIce').textContent = `${hTxt}Volume ${fr(p.V * 1e6, 2)} cm³ · mass ${fr(mass, 1)} g ${p.m > 0 ? '(weighed)' : '(calculated)'} · equivalent cube side ${fr(p.a0 * 100, 2)} cm`;
  $('dF').textContent = `Exposed surface fraction f = ${fr(p.f, 2)} (${6 - $('pN').value} faces in the air)`;
  $('dBox').textContent = `Wall area A = ${fr(p.A, 3)} m² · R_box calculated ${fr(p.RbCalc, 2)} K/W, used ${fr(p.Rb, 2)} K/W (leak factor ${fr(p.k, 2)})`;
}
document.querySelectorAll('input').forEach(i => i.addEventListener('input', showDerived));

// ===================== Calcul de l'essai à partir du journal =====================
// Énergie reçue = somme de (T_ext - T_int) / R_box x intervalle, sur tout le journal
function computeRun(c = { st, ice, rows }) {
  const S = c.st, R = c.rows;
  if (!S || !S.run || !c.ice) return null;
  const p = readParams();
  let E = 0;
  const pts = [];
  const live = useLive();
  const pred0 = parseFloat(c.ice.pred0);
  const nW = Math.max(1, Math.round(600 / S.iv));                  // fenêtre de 10 min pour la puissance mesurée
  const pw = R.map(([te, ti]) => (te != null && ti != null) ? Math.max(0, te - ti) / p.Rb : 0);
  const pMoy = k => { let s = 0, n = 0; for (let j = Math.max(0, k - nW + 1); j <= k; j++) { s += pw[j]; n++; } return n ? s / n : 0; };
  for (let k = 0; k < R.length; k++) {
    const [te, ti] = R[k];
    const t = k * S.iv;
    if (k > 0) {
      const [pe, pi] = R[k - 1];
      if (pe != null && pi != null) E += Math.max(0, pe - pi) / p.Rb * S.iv;
    }
    const r = model(p, E, te ?? 25, pMoy(k), t);
    if (!live && pred0 > 0) r.tRest = anchoredRest(pred0, t);
    pts.push({ t, te, ti, frac: r.frac, frac100: r.frac * 100, tRest: r.tRest });
  }
  // Morceau entre la dernière ligne du journal et maintenant
  const tLast = (R.length - 1) * S.iv;
  if (R.length && S.te != null && S.ti != null && S.el > tLast)
    E += Math.max(0, S.te - S.ti) / p.Rb * (S.el - tLast);
  const res = model(p, E, S.te ?? (R.length ? R[R.length - 1][0] : 25), R.length ? pMoy(R.length - 1) : null, S.el);
  if (!live && pred0 > 0) res.tRest = anchoredRest(pred0, S.el);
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

// Proposition de fin : le laser passe, mais c'est l'utilisateur qui confirme
function showCandidate() {
  const on = st.run === 1 && st.end !== 1 && st.cand === 1 && ice;
  $('candAlert').style.display = on ? 'block' : 'none';
  if (!on) return;
  const clock = new Date(+ice.epoch + st.cs * 1000).toLocaleTimeString('en-GB', { hour: '2-digit', minute: '2-digit', second: '2-digit' });
  $('candText').textContent = `The laser reaches the sensor since ${clock} (${formatDuration(st.cs)} after the start). Is the ice cube fully melted? ` +
    `“Yes” ends the experiment at that time. “No” keeps measuring (the question comes back in 5 min if the laser still gets through). ` +
    `If it melts later, use “Melting finished”.`;
}

// Ligne d'état de l'envoi au serveur (c'est la carte qui envoie, la page ne fait que l'afficher)
function showSend() {
  const el = $('sendInfo');
  if (!el) return;
  const s = st.snd;
  if (st.run !== 1 || !s) { el.textContent = ''; el.className = 'sub'; return; }
  if (!s.req) { el.textContent = 'Server sending: off (not ticked at start)'; el.className = 'sub'; return; }
  if (!s.on) {
    el.textContent = 'Server sending IMPOSSIBLE: ' + (st.wm === 0 ? 'the board is not on the phone Wi-Fi (access point mode)' : 'server or prediction missing in the board settings');
    el.className = 'sub bad';
    return;
  }
  const wifi = st.wm === 1 ? '' : ' | Wi-Fi LOST, retrying';
  const last = s.age >= 0 ? `last: ${s.min} min, HTTP ${s.code}, ${s.age} s ago` : 'first send in progress';
  el.textContent = `Server: ${s.ok} sent, ${s.ko} failed (${last})${wifi}` + (s.rep ? ` | reply: ${s.rep}` : '');
  const z = { 1: ' | FINAL 0: sending…', 2: ' | FINAL 0 SENT: experience closed on the server', 3: ' | FINAL 0 FAILED: send 0 by hand on the server' }[s.zero];
  if (z) el.textContent += z;
  if (st.end === 1 && !s.zero && st.by === 2) el.textContent += ' | ended by button: no 0 sent to the server';
  el.className = 'sub' + ((s.ko > 0 && s.code === 0) || st.wm !== 1 || s.zero === 3 ? ' bad' : '');
}

function render() {
  showSend();
  showCandidate();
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
  $('journalInfo').textContent = `Journal: ${rows.length}/${st.n} lines loaded from the ice box`;
  const run = computeRun();
  $('elapsed').textContent = formatDuration(st.el);
  const pred0 = parseFloat(ice.pred0);
  let html = `Predicted at start: <b>${formatDuration(pred0)}</b>`;

  if (st.end === 1) {
    const by = st.by === 1 ? 'laser, confirmed by user' : 'button';
    const endAt = new Date(+ice.epoch + st.el * 1000).toLocaleTimeString('en-GB', { hour: '2-digit', minute: '2-digit' });
    $('remaining').textContent = 'Melted';
    $('endTime').textContent = `Melting finished after ${formatDuration(st.el)} (at ${endAt})`;
    const err = (pred0 - st.el) / st.el * 100;
    html += `<br>Real melting time: <b>${formatDuration(st.el)}</b> (${by})` +
            `<br>Error: <b>${err > 0 ? '+' : ''}${fr(err, 1)} %</b> (${err > 0 ? 'model too slow' : 'model too fast'})`;
    if (st.by === 1) {
      $('meltAlert').textContent = `Ice cube melted: the laser reached the sensor (confirmed) at ${endAt}, after ${formatDuration(st.el)}.`;
      $('meltAlert').style.display = 'block';
    }
    if (lastEnd === 0) {
      log(`--- ICE MELTED after ${formatDuration(st.el)} (${by}) ---`);
      lastEnd = 1;
    }
    if (!autoFileDone && logComplete()) { autoFileDone = true; downloadFile(); }   // fichier téléchargé à la fin, seulement si le journal est complet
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
    await syncLog();
    saveBackup();
    render();
  } catch (e) {
    setStatus('Ice box not reachable: join the same Wi-Fi as the board (phone hotspot, or “IceBox-K1”)', 'err');
  }
  busy = false;
}

// ===================== Journal de la carte : chargement par blocs, toujours vérifié =====================
// Chaque bloc est contrôlé (lignes complètes, 3 nombres). Un bloc coupé ou vide n'est jamais gardé :
// on réessaie au tick suivant. Le fichier de l'essai n'est créé que si tout le journal est chargé.
const LOG_CHUNK = 150;
const logComplete = () => !!st && st.n > 0 && rows.length >= st.n;

async function syncLog() {
  if (st.iv !== lastIv || st.n < rows.length) { rows = []; lastIv = st.iv; }   // la carte a changé d'intervalle : tout recharger
  for (let guard = 0; rows.length < st.n && guard < 30; guard++) {
    const from = rows.length;
    const txt = await (await api(`/api/log?from=${from}&n=${LOG_CHUNK}`)).text();
    const parts = txt.split('\n');
    parts.pop();                                    // vide si la réponse finit par un retour à la ligne, sinon ligne coupée
    let got = 0;
    for (const l of parts) {
      const f = l.split(',');
      if (f.length !== 3) break;
      const [e, i, las] = f.map(Number);
      if (isNaN(e) || isNaN(i) || isNaN(las)) break;
      rows.push([e === -32768 ? null : e / 100, i === -32768 ? null : i / 100, las]);
      got++;
    }
    if (got === 0) break;                           // rien de valide : on réessaiera
  }
}

// ===================== Sauvegarde dans ce navigateur =====================
// Si la carte est débranchée ou réinitialisée, l'essai reste sur cet appareil et se télécharge depuis
// « Settings & data > Backup ». Mise à jour toutes les 30 s pendant l'essai, et à la fin.
const BK = 'icebox_k1_backup';
let lastBackup = 0, endBackedUp = false;

function readBackup() {
  try { return JSON.parse(localStorage.getItem(BK) || 'null'); } catch (e) { return null; }
}
function writeBackup(b) {
  try { localStorage.setItem(BK, JSON.stringify(b)); return true; } catch (e) { return false; }
}
function saveBackup() {
  if (!st || !st.run || !ice || !logComplete()) return;
  const now = Date.now();
  const ended = st.end === 1;
  if (ended ? endBackedUp : now - lastBackup < 30000) return;
  const old = readBackup();
  const same = old && old.ep === +ice.epoch;
  const ok = writeBackup({
    ep: +ice.epoch, ts: now, dl: same ? old.dl : false, q: st.q, rows,
    st: { run: 1, end: st.end, by: st.by, el: st.el, iv: st.iv, n: st.n, te: st.te, ti: st.ti, cal: st.cal }
  });
  if (ok) { lastBackup = now; if (ended) endBackedUp = true; }
  showBackup();
}
function showBackup() {
  const b = readBackup();
  const el = $('backupInfo');
  if (!b) { el.textContent = 'No backup on this device yet (it is saved while an experiment runs and this page is open).'; el.className = 'derived'; return; }
  const t = ms => new Date(ms).toLocaleString('en-GB', { day: '2-digit', month: '2-digit', hour: '2-digit', minute: '2-digit' });
  el.textContent = `Experiment started ${t(b.ep)}: ${b.rows.length} lines saved at ${t(b.ts)}${b.st.end ? ' (finished)' : ''}. ${b.dl ? 'File already downloaded.' : 'Not downloaded yet.'}`;
  el.className = 'derived ' + (b.dl ? 'ok' : 'warn');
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
const SETTING_IDS = ['pN', 'pBL', 'pBW', 'pBH', 'pE', 'pLam', 'pHo', 'pHi', 'pH', 'pK'];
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
  const bk = readBackup();
  if (bk && !bk.dl && !confirm('The backup of the previous experiment has not been downloaded yet. A new experiment will replace it. Continue? (Cancel, then Settings & data > Backup to download it.)')) return;
  ICE_IDS.forEach(id => $(id).value = '');
  $('pTi').value = -18;          // température du congélateur supposée (à corriger si mesurée)
  applyShape();
  $('iceDialog').showModal();
  $('pL').focus();
};
ICE_IDS.forEach(id => $(id).addEventListener('input', () => $('dlgStart').disabled = !iceReady()));
$('dlgCancel').onclick = () => $('iceDialog').close();

$('dlgStart').onclick = async () => {
  if (!iceReady() || !st) return;
  if (st.cc && st.cc.on === 1) { alert('Calibration in progress: wait until it is finished.'); return; }
  if (!st.cal.at && !confirm('The sensors are not calibrated. Start the experiment anyway?')) return;
  const p = readParams();
  const pred0 = model(p, 0, st.te ?? 25).tRest;
  // Tout ce qu'il faut pour refaire le calcul plus tard est gardé par la carte
  const q = new URLSearchParams({ epoch: Date.now(), pred0: Math.round(pred0 ?? 0),
    send: $('pSend').checked ? 1 : 0, shape: $('shapeFrustum').checked ? 'frustum' : 'box' });
  [...ICE_IDS, ...SETTING_IDS].forEach(id => q.set(id, $(id).value));
  $('iceDialog').close();
  await api('/api/start?' + q.toString());
  rows = []; autoFileDone = false; lastEnd = 0; endBackedUp = false; lastBackup = 0;
  log('--- Experiment started at ' + new Date().toLocaleTimeString('en-GB') + ' ---');
  poll();
};

$('btnCandYes').onclick = async () => { await api('/api/confirm'); poll(); };
$('btnCandNo').onclick = async () => { await api('/api/continue'); log('--- Laser end proposal declined: still measuring ---'); poll(); };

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
// Fait par la carte elle-même (la page peut être fermée) : les 2 capteurs sont dans le même air,
// la carte moyenne 3 min de mesures brutes, corrige chacun vers la moyenne des deux
// et garde la correction en EEPROM. La page affiche seulement l'avancement.
function showCal() {
  const cc = st.cc || {}, c = st.cal;
  const busy = cc.on === 1;
  const inRun = st.run === 1 && st.end !== 1;
  $('btnCal').disabled = busy || inRun;
  $('btnCalClear').disabled = busy;
  $('btnCal').textContent = busy ? 'Calibrating…' : 'Calibrate (3 min)';
  $('calBarBox').hidden = !busy;
  let txt, cls;
  if (busy) {
    $('calBar').style.width = Math.min(100, cc.k / cc.n * 100) + '%';
    txt = `Calibrating… ${cc.k}/${cc.n} s · room ${fr(cc.me, 2)} °C · box ${fr(cc.mi, 2)} °C. Keep the box open and do not touch it.`;
    cls = '';
  } else if (cc.fail === 1) {
    txt = 'Calibration failed: a temperature sensor could not be read. Check the wiring and try again.';
    cls = 'warn';
  } else if (!c.at) {
    txt = 'Not calibrated yet.'; cls = 'warn';
  } else {
    const when = new Date(c.at * 1000).toLocaleString('en-GB', { day: '2-digit', month: '2-digit', hour: '2-digit', minute: '2-digit' });
    txt = `Calibrated ${when}: difference was ${fr(c.d, 2)} °C. Corrections: room ${c.e >= 0 ? '+' : ''}${fr(c.e, 2)} °C, box ${c.i >= 0 ? '+' : ''}${fr(c.i, 2)} °C.`;
    cls = 'ok';
    if (c.dr != null && Math.abs(c.dr) > 0.1) {
      txt += ` Warning: the temperatures were still changing during the measure (drift ${fr(c.dr, 2)} °C). Wait longer with the box open and calibrate again.`;
      cls = 'warn';
    } else if (Math.abs(c.d) > 1) {
      txt += ' Warning: the two sensors differ by more than 1 °C. Check that both are in the same air and correctly wired.';
      cls = 'warn';
    }
  }
  $('calStatus').textContent = txt; $('calStatus').className = 'derived ' + cls;
  $('dlgCal').textContent = (!busy && !c.at && cc.fail !== 1) ? 'Sensors not calibrated: see Sensor calibration on the Experiment tab.' : txt;
  $('dlgCal').className = 'derived ' + cls;
}

$('btnCal').onclick = async () => {
  if (!st) { $('calStatus').textContent = 'Connect to the ice box Wi-Fi first.'; return; }
  if (st.run && !st.end) { log('Calibration is not possible during an experiment.'); return; }
  await api('/api/calstart?at=' + Math.round(Date.now() / 1000));
  log('--- Calibration started (3 min) ---');
  poll();
};
$('btnCalClear').onclick = async () => {
  await api('/api/cal?ext=0&int=0&diff=&at=0');
  log('--- Calibration cleared ---');
  poll();
};

// ===================== Fichier de l'essai =====================
// En tête : infos de l'essai (lignes #). Puis une ligne par entrée du journal de la carte.
function buildFile(c) {
  const S = c.st, i = c.ice, R = c.rows;
  const n = (x, d = 3) => (x == null || isNaN(x)) ? '' : Number(x).toFixed(d).replace('.', ',');
  const t0 = +i.epoch;
  const t = ms => new Date(ms).toLocaleString('en-GB');
  const run = computeRun(c);
  const ended = S.end === 1;
  const err = ended ? (+i.pred0 - S.el) / S.el * 100 : null;
  // Erreur moyenne de la prévision sur tout l'essai : total estimé (écoulé + restant) comparé à la vraie durée
  const dev = ended ? run.pts.filter(q => q.tRest != null && q.t <= S.el).map(q => Math.abs(q.t + q.tRest - S.el)) : [];
  const meanErrMin = dev.length ? dev.reduce((a, b) => a + b, 0) / dev.length / 60 : null;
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
    ['box_leak_factor', i.pK || 'not used'],
    ['calibration_offsets_C', `room ${n(S.cal.e, 2)} / box ${n(S.cal.i, 2)}`],
    ['log_interval_s', S.iv],
    ['log_lines', R.length],
    ['predicted_at_start_min', n(+i.pred0 / 60, 1)],
    ['ended', ended ? t(t0 + S.el * 1000) : 'not finished'],
    ['ended_by', ended ? (S.by === 1 ? 'laser, confirmed by user' : 'button') : ''],
    ['real_duration_min', ended ? n(S.el / 60, 1) : ''],
    ['error_pct_of_start_prediction', n(err, 1)],
    ['mean_error_min_until_end', n(meanErrMin, 1)],
    ['estimate_mode', useLive() ? 'live heat-balance correction' : 'anchored on start prediction']
  ].map(([k, v]) => '# ' + k + ';' + v);
  const head = 'time;elapsed_s;T_room_C;T_box_C;dT_C;laser_raw;ice_pct_model;remaining_model_min;predicted_total_min;real_total_min';
  const lines = R.map((r, k) => [t(t0 + k * S.iv * 1000), k * S.iv, n(r[0], 2), n(r[1], 2),
    r[0] != null && r[1] != null ? n(r[0] - r[1], 2) : '', r[2], n(run.pts[k] ? run.pts[k].frac * 100 : null, 1),
    run.pts[k] && run.pts[k].tRest != null ? n(run.pts[k].tRest / 60, 1) : '',
    run.pts[k] && run.pts[k].tRest != null ? n((k * S.iv + run.pts[k].tRest) / 60, 1) : '',
    ended ? n(S.el / 60, 1) : ''].join(';'));
  return meta.join('\n') + '\n' + head + '\n' + lines.join('\n') + '\n';
}

// Enregistre le fichier, sauf s'il n'a aucune ligne de mesure : jamais de fichier vide
function saveFile(c) {
  if (!c.rows.length) { log('No measurement lines: file not created.'); return false; }
  const d = new Date(+c.ice.epoch);
  const name = `icebox_K1_${d.toISOString().slice(0, 10)}_${String(d.getHours()).padStart(2, '0')}h${String(d.getMinutes()).padStart(2, '0')}.csv`;
  const a = document.createElement('a');
  a.href = URL.createObjectURL(new Blob([buildFile(c)], { type: 'text/csv' }));
  a.download = name;
  a.click();
  log(`--- File downloaded: ${name} (${c.rows.length} lines) ---`);
  const b = readBackup();
  if (b && b.ep === +c.ice.epoch) { b.dl = true; writeBackup(b); showBackup(); }
  return true;
}

async function downloadFile() {
  if (!st || !st.run || !ice) { log('No experiment to download yet.'); return; }
  if (!logComplete()) {
    log(`Journal not fully loaded (${rows.length}/${st.n} lines): loading it first…`);
    try { await syncLog(); } catch (e) { /* on réessaie plus bas */ }
  }
  if (!logComplete()) { log('The journal could not be loaded completely: no file created. Try again in a few seconds.'); return; }
  saveFile({ st, ice, rows });
}
$('btnFile').onclick = downloadFile;

// Fichier de secours : refait le CSV depuis la copie gardée dans ce navigateur (la carte n'est plus nécessaire)
$('btnBackup').onclick = () => {
  const b = readBackup();
  if (!b) { log('No backup on this device.'); showBackup(); return; }
  const q = Object.fromEntries(new URLSearchParams(b.q));
  applyIce(q);                                      // remet les réglages de l'essai dans les champs pour le calcul du modèle
  saveFile({ st: b.st, ice: q, rows: b.rows });
};

// ===================== Onglets =====================
document.querySelectorAll('.tab').forEach(t => t.onclick = () => {
  document.querySelectorAll('.tab').forEach(x => x.classList.toggle('active', x === t));
  document.querySelectorAll('.page').forEach(pg => pg.classList.toggle('active', pg.id === t.dataset.page));
  if (st) render();
});

window.addEventListener('resize', () => st && render());
showDerived();
showBackup();
poll();
setInterval(poll, 1000);
</script>
</body>
</html>
)=====";
