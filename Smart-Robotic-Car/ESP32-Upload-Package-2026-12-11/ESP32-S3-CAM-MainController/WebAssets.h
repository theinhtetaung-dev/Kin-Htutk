#pragma once
extern const char INDEX_HTML[] PROGMEM;
extern const char WEB_MANIFEST[] PROGMEM;
extern const char SERVICE_WORKER[] PROGMEM;
extern const char APP_ICON[] PROGMEM;
const char INDEX_HTML[] PROGMEM=R"HTML(<!doctype html>
<html lang="en">
  <head>
    <meta charset="utf-8" />
    <meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover" />
    <meta name="theme-color" content="#07111f" />
    <meta name="mobile-web-app-capable" content="yes" />
    <meta name="apple-mobile-web-app-capable" content="yes" />
    <meta name="apple-mobile-web-app-status-bar-style" content="black-translucent" />
    <meta name="apple-mobile-web-app-title" content="Robot Car" />
    <title>Smart Robotic Car</title>
    <link rel="manifest" href="/manifest.webmanifest" />
    <link rel="icon" href="/app-icon.svg" type="image/svg+xml" />
    <link rel="apple-touch-icon" href="/app-icon.svg" />
    <style>:root {
  color-scheme: dark;
  font: 16px/1.4 Inter, ui-sans-serif, system-ui, -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif;
  --bg: #07111f; --surface: #101d2e; --surface-raised: #17263a; --border: #26384d;
  --text: #eef6ff; --muted: #8fa5bc; --accent: #22d3ee; --accent-dark: #083344;
  --success-dark: #052e16; --danger-dark: #450a0a;
}
* { box-sizing: border-box; }
body { min-width: 320px; min-height: 100vh; margin: 0; background: var(--bg); color: var(--text); }
body.install-prompt-open { overflow: hidden; }
button, select, input { font: inherit; }
button, select { min-height: 46px; }
button { border: 1px solid var(--border); border-radius: 12px; background: var(--surface-raised); color: var(--text); font-weight: 700; cursor: pointer; touch-action: none; -webkit-tap-highlight-color: transparent; }
button:active { background: #20344c; transform: scale(.98); }
button:disabled { opacity: .45; cursor: not-allowed; transform: none; }
button:focus-visible, select:focus-visible, input:focus-visible { outline: 3px solid var(--accent); outline-offset: 2px; }
.app-shell { width: min(100%, 1180px); margin: 0 auto; padding: max(18px, env(safe-area-inset-top)) 16px max(22px, env(safe-area-inset-bottom)); }
.app-header, .header-actions, .section-heading, .select-action, .system-actions, .camera-actions, .camera-settings-title, .peripheral-actions { display: flex; align-items: center; }
.app-header { justify-content: space-between; gap: 16px; margin-bottom: 12px; }
.header-actions { gap: 8px; }
.screen-rotation { min-height: 38px; padding: 0 12px; font-size: .75rem; }
.visually-hidden { position: absolute; width: 1px; height: 1px; overflow: hidden; clip: rect(0, 0, 0, 0); white-space: nowrap; clip-path: inset(50%); }
.install-prompt[hidden] { display: none; }
.install-prompt { position: fixed; inset: 0; z-index: 100; display: grid; place-items: center; background: #020617cc; padding: 18px; backdrop-filter: blur(8px); }
.install-prompt-card { width: min(100%, 430px); display: grid; grid-template-columns: 64px 1fr; gap: 14px; border: 1px solid #31506b; border-radius: 20px; background: var(--surface); padding: 18px; box-shadow: 0 24px 70px #000c; }
.install-prompt-card img { border-radius: 16px; }
.install-prompt-copy h2 { margin-bottom: 6px; }
.install-prompt-copy > p:last-child { color: var(--muted); font-size: .82rem; }
.install-prompt-actions { grid-column: 1 / -1; display: grid; grid-template-columns: 1fr 1.4fr; gap: 8px; }
.install-prompt-actions button { padding: 0 12px; }
h1, h2, p { margin: 0; }
h1 { font-size: clamp(1.45rem, 5vw, 2rem); letter-spacing: -.04em; }
h2 { font-size: 1.1rem; letter-spacing: -.02em; }
.eyebrow { margin-bottom: 3px; color: var(--accent); font-size: .68rem; font-weight: 800; letter-spacing: .14em; }
.connection-badge, .rotation-value, .speed-value { flex: 0 0 auto; border: 1px solid var(--border); border-radius: 999px; background: var(--surface); color: var(--muted); padding: 7px 11px; font-size: .75rem; font-weight: 800; }
.connection-badge.online { border-color: #166534; color: #86efac; }
.connection-badge.offline { border-color: #7f1d1d; color: #fca5a5; }
.notice { margin-bottom: 14px; border: 1px solid #713f12; border-radius: 12px; background: #2b210d; color: #fde68a; padding: 10px 12px; font-size: .8rem; }
main { display: grid; grid-template-columns: minmax(0, 1.55fr) minmax(320px, .75fr); gap: 14px; align-items: start; }
section { min-width: 0; border: 1px solid var(--border); border-radius: 18px; background: var(--surface); padding: 15px; box-shadow: 0 10px 24px #00000033; }
.section-heading { justify-content: space-between; gap: 12px; margin-bottom: 14px; }
.camera-card { position: relative; }
.system-card { grid-column: 1; }
.servo-card { grid-column: 2; }
.camera-viewport { position: relative; display: grid; place-items: center; width: 100%; aspect-ratio: 16 / 9; overflow: hidden; border: 1px solid #1e3a4b; border-radius: 14px; background: #020617; }
.camera-viewport img { position: relative; z-index: 1; display: block; width: 100%; height: 100%; object-fit: contain; transition: transform .2s ease; }
.camera-viewport img:not([src]) { display: none; }
.camera-viewport canvas { position: absolute; inset: 0; z-index: 2; width: 100%; height: 100%; pointer-events: none; transition: transform .2s ease; }
.camera-placeholder { position: absolute; color: #52677d; font-size: .8rem; }
.camera-settings { position: relative; z-index: 5; }
.camera-settings summary { min-height: 38px; display: grid; place-items: center; border: 1px solid var(--border); border-radius: 11px; background: var(--surface-raised); color: var(--text); padding: 0 12px; font-size: .78rem; font-weight: 800; cursor: pointer; list-style: none; }
.camera-settings summary::-webkit-details-marker { display: none; }
.camera-settings[open] summary { border-color: #0e7490; color: #67e8f9; }
.camera-settings-panel { position: absolute; top: calc(100% + 8px); right: 0; width: min(330px, calc(100vw - 42px)); border: 1px solid var(--border); border-radius: 14px; background: #0b1726; padding: 12px; box-shadow: 0 16px 36px #000a; }
.camera-settings-title { justify-content: space-between; gap: 10px; margin-bottom: 10px; font-size: .82rem; }
.camera-actions { display: grid; grid-template-columns: repeat(2, 1fr); gap: 8px; }
.camera-actions button { padding: 0 10px; }
.resolution-row { display: grid; gap: 6px; margin-top: 10px; color: var(--muted); font-size: .75rem; font-weight: 700; }
.resolution-row select { width: 100%; }
.embedded-drive { display: grid; grid-template-columns: minmax(0, 1fr) minmax(230px, .8fr); align-items: center; gap: 18px; margin-top: 12px; border-top: 1px solid var(--border); padding-top: 12px; }
.embedded-drive .section-heading { margin-bottom: 9px; }
.embedded-drive .speed-control input { margin-bottom: 0; }
.detection-card { grid-column: 1; }
.detection-badge { border: 1px solid var(--border); border-radius: 999px; color: var(--muted); padding: 7px 11px; font-size: .75rem; font-weight: 800; }
.detection-badge.active { border-color: #166534; color: #86efac; }
.detection-form { display: grid; grid-template-columns: repeat(4, minmax(0, 1fr)); gap: 10px; }
.detection-form label { display: grid; gap: 6px; color: var(--muted); font-size: .75rem; font-weight: 700; }
.detection-form input, .detection-form select { width: 100%; min-height: 42px; border: 1px solid var(--border); border-radius: 10px; background: #0b1726; color: var(--text); padding: 0 10px; }
.detection-form input[type="color"] { padding: 4px; }
.detection-form input[type="range"] { min-height: 24px; padding: 0; accent-color: var(--accent); }
.detection-help { margin-top: 9px; color: var(--muted); font-size: .72rem; }
.detection-actions { display: flex; gap: 8px; margin-top: 10px; }
.detection-actions button { flex: 1; padding: 0 12px; }
.detection-result { margin-top: 10px; border: 1px solid var(--border); border-radius: 11px; background: #0b1726; color: var(--muted); padding: 11px; font-size: .8rem; }
.detection-result.found { border-color: #166534; color: #86efac; }
.primary { border-color: #0e7490; background: var(--accent-dark); color: #67e8f9; }
.success { border-color: #166534; background: var(--success-dark); color: #86efac; }
.danger { border-color: #991b1b; background: #b91c1c; color: #fff; }
.danger-soft { border-color: #7f1d1d; background: var(--danger-dark); color: #fca5a5; }
.compact { min-height: 38px; padding: 0 14px; font-size: .82rem; }
.peripheral-actions { gap: 7px; }
.status-grid { display: grid; grid-template-columns: repeat(3, 1fr); gap: 8px; margin-bottom: 14px; }
.status-item { border: 1px solid var(--border); border-radius: 11px; background: #0b1726; padding: 9px; }
.status-item span { display: block; color: var(--muted); font-size: .68rem; text-transform: uppercase; letter-spacing: .08em; }
.status-item strong { display: block; margin-top: 3px; font-size: .85rem; }
.status-item strong.ok { color: #86efac; }
.status-item strong.error { color: #fca5a5; }
.status-message { grid-column: 1 / -1; color: var(--muted); text-align: center; padding: 18px; }
.mode-row { border-top: 1px solid var(--border); padding-top: 13px; }
.mode-row > label, .speed-control > span { display: block; margin-bottom: 7px; color: var(--muted); font-size: .78rem; font-weight: 700; }
.select-action { gap: 8px; }
select { flex: 1; border: 1px solid var(--border); border-radius: 12px; background: #0b1726; color: var(--text); padding: 0 12px; }
.select-action button { padding: 0 18px; }
.system-actions { display: grid; grid-template-columns: repeat(2, 1fr); gap: 8px; margin-top: 10px; }
.system-actions button { padding: 0 10px; }
.system-actions .danger { grid-column: span 2; }
.speed-control input { width: 100%; margin: 5px 0 16px; accent-color: var(--accent); }
.speed-value { color: #67e8f9; }
.control-pad { display: grid; grid-template: repeat(3, 58px) / repeat(3, minmax(0, 82px)); justify-content: center; gap: 8px; }
.control-pad button { min-width: 0; padding: 4px; font-size: .8rem; }
.control-pad .up { grid-area: 1 / 2; } .control-pad .left { grid-area: 2 / 1; }
.control-pad .center { grid-area: 2 / 2; } .control-pad .right { grid-area: 2 / 3; }
.control-pad .down { grid-area: 3 / 2; }
footer { padding: 22px 0 4px; color: #52677d; font-size: .72rem; text-align: center; }
@media (max-width: 620px) {
  .app-shell { padding-left: 10px; padding-right: 10px; }
  main { grid-template-columns: 1fr; } .camera-card, .detection-card, .system-card { grid-column: auto; }
  .embedded-drive { grid-template-columns: 1fr; gap: 10px; }
  .detection-form { grid-template-columns: repeat(2, minmax(0, 1fr)); }
  section { border-radius: 16px; padding: 13px; } .status-grid { grid-template-columns: repeat(2, 1fr); }
}
@media (max-width: 860px) {
  main { grid-template-columns: 1fr; }
  .camera-card, .detection-card, .system-card, .servo-card { grid-column: auto; }
}
@media (max-width: 380px) {
  .install-prompt-card { grid-template-columns: 52px 1fr; padding: 15px; }
  .install-prompt-card img { width: 52px; height: 52px; }
  .header-actions { gap: 5px; }
  .screen-rotation { max-width: 88px; padding: 0 7px; font-size: .68rem; }
  .connection-badge { max-width: 94px; overflow: hidden; text-overflow: ellipsis; }
  .camera-settings summary { padding: 0 9px; }
}
@media (orientation: landscape) and (max-width: 950px) and (max-height: 600px) {
  .app-shell {
    width: 100%;
    padding: max(8px, env(safe-area-inset-top)) max(10px, env(safe-area-inset-right)) max(10px, env(safe-area-inset-bottom)) max(10px, env(safe-area-inset-left));
  }
  .app-header { margin-bottom: 6px; }
  .app-header .eyebrow { display: none; }
  h1 { font-size: 1.15rem; }
  .connection-badge { padding: 5px 9px; }
  .screen-rotation { min-height: 34px; padding: 0 9px; font-size: .68rem; }
  .notice { margin-bottom: 8px; padding: 6px 10px; font-size: .7rem; }
  main { grid-template-columns: minmax(0, 1.45fr) minmax(250px, .85fr); gap: 8px; }
  section { padding: 10px; border-radius: 14px; }
  .camera-card { grid-column: 1; }
  .system-card { grid-column: 1; }
  .detection-card { grid-column: 1; }
  .servo-card { grid-column: 2; }
  .section-heading { margin-bottom: 8px; }
  h2 { font-size: .95rem; }
  .camera-viewport { border-radius: 10px; }
  .camera-actions { gap: 5px; }
  .camera-actions button { min-height: 40px; padding: 0 5px; font-size: .7rem; }
  .resolution-row { gap: 5px; margin-top: 7px; }
  .resolution-row select { min-height: 40px; font-size: .75rem; }
  .embedded-drive { grid-template-columns: minmax(0, 1fr) minmax(210px, .8fr); gap: 10px; margin-top: 8px; padding-top: 8px; }
  .speed-control input { margin-bottom: 8px; }
  .control-pad { grid-template: repeat(3, 48px) / repeat(3, minmax(0, 68px)); gap: 6px; }
  .control-pad button { min-height: 48px; font-size: .72rem; }
  footer { padding-top: 12px; }
}
@media (prefers-reduced-motion: reduce) { *, *::before, *::after { scroll-behavior: auto !important; transition: none !important; } }
</style>
  </head>
  <body>
    <div id="installPrompt" class="install-prompt" role="dialog" aria-modal="true" aria-labelledby="installTitle" hidden>
      <div class="install-prompt-card">
        <img src="/app-icon.svg" alt="" width="64" height="64" />
        <div class="install-prompt-copy">
          <p class="eyebrow">INSTALL APP</p>
          <h2 id="installTitle">Add Robot Car to your device</h2>
          <p id="installMessage">Install the controller for quick access and a full-screen app experience.</p>
        </div>
        <div class="install-prompt-actions">
          <button id="dismissInstall">Not now</button>
          <button id="installApp" class="primary">Install app</button>
        </div>
      </div>
    </div>
    <div class="app-shell">
      <header class="app-header">
        <div><p class="eyebrow">REMOTE CONTROL</p><h1>Smart Robotic Car</h1></div>
        <div class="header-actions">
          <button id="rotateScreen" class="screen-rotation" type="button" title="Switch between portrait and landscape">Rotate screen</button>
          <span id="connectionBadge" class="connection-badge">Connecting</span>
        </div>
      </header>
      <span id="rotationStatus" class="visually-hidden" role="status" aria-live="polite"></span>
      <p class="notice">Local control only. Keep a physical power disconnect within reach.</p>
      <main>
        <section class="camera-card">
          <div class="section-heading">
            <div><p class="eyebrow">LIVE FEED</p><h2>Camera</h2></div>
            <details class="camera-settings">
              <summary aria-label="Open camera settings">⚙ Settings</summary>
              <div class="camera-settings-panel">
                <div class="camera-settings-title"><strong>Camera settings</strong><output id="rotationValue" class="rotation-value">0°</output></div>
                <div class="camera-actions">
                  <button id="startStream" class="primary">Start</button>
                  <button id="stopStream">Stop</button>
                  <button id="rotateCamera" aria-label="Rotate camera view 90 degrees">Rotate</button>
                  <button id="fullScreen">Full screen</button>
                </div>
                <label class="resolution-row" for="cameraResolution"><span>Camera resolution</span>
                  <select id="cameraResolution">
                    <option value="qvga">320 × 240</option>
                    <option value="vga">640 × 480</option>
                    <option value="svga">800 × 600</option>
                    <option value="xga">1024 × 768</option>
                  </select>
                </label>
              </div>
            </details>
          </div>
          <div id="cameraViewport" class="camera-viewport">
            <img id="camera" alt="Camera connection is not active" />
            <canvas id="detectionOverlay" aria-hidden="true"></canvas>
            <span class="camera-placeholder">Camera stream is stopped</span>
          </div>
          <div class="embedded-drive">
            <div class="embedded-drive-settings">
              <div class="section-heading">
                <div><p class="eyebrow">MOVEMENT</p><h2>Driver control</h2></div>
                <output id="speedValue" class="speed-value">120</output>
              </div>
              <label class="speed-control" for="speed"><span>Speed</span><input id="speed" type="range" min="0" max="255" value="120" /></label>
            </div>
            <div class="control-pad" aria-label="Drive controls">
              <button data-drive="F" class="up">Forward</button><button data-drive="L" class="left">Left</button>
              <button data-drive="S" class="center danger-soft">Stop</button><button data-drive="R" class="right">Right</button>
              <button data-drive="B" class="down">Back</button>
            </div>
          </div>
        </section>
        <section class="detection-card">
          <div class="section-heading">
            <div><p class="eyebrow">IMAGE PROCESSING</p><h2>Shape detection</h2></div>
            <span id="detectionBadge" class="detection-badge">Stopped</span>
          </div>
          <div class="detection-form">
            <label>Shape<select id="targetShape"><option value="circle">Circle</option><option value="square">Square</option></select></label>
            <label>Minimum size (px)<input id="targetSize" type="number" min="5" max="1024" value="40" inputmode="numeric" /></label>
            <label>Color<input id="targetColor" type="color" value="#ff0000" /></label>
            <label>Tolerance <output id="toleranceValue">45</output><input id="colorTolerance" type="range" min="5" max="150" value="45" /></label>
          </div>
          <p class="detection-help">Objects equal to or larger than the minimum size are valid.</p>
          <div class="detection-actions"><button id="startDetection" class="primary">Start detection</button><button id="stopDetection">Stop</button></div>
          <div id="detectionResult" class="detection-result" role="status" aria-live="polite">Choose the target settings and start detection.</div>
        </section>
        <section class="system-card">
          <div class="section-heading"><div><p class="eyebrow">VEHICLE</p><h2>System</h2></div></div>
          <div id="status" class="status-grid" aria-live="polite"><span class="status-message">Connecting...</span></div>
          <div class="mode-row">
            <label for="mode">Driving mode</label>
            <div class="select-action">
              <select id="mode"><option value="1">Manual</option><option value="2">Automatic</option><option value="3">Web</option></select>
              <button id="setMode" class="primary">Apply</button>
            </div>
          </div>
          <div class="system-actions">
            <button id="arm" class="success">Arm</button><button id="disarm">Disarm</button>
            <button id="reset">Reset stop</button><button id="estop" class="danger">Emergency stop</button>
          </div>
        </section>
        <section class="servo-card">
          <div class="section-heading">
            <div><p class="eyebrow">CAMERA MOUNT</p><h2>Servo control</h2></div>
            <div class="peripheral-actions">
              <button id="toggleServo" class="compact primary">Enable servo</button>
              <button id="home" class="compact">Home</button>
            </div>
          </div>
          <div class="control-pad" aria-label="Servo controls">
            <button data-servo="U" class="up">Up</button><button data-servo="L" class="left">Left</button>
            <button data-servo="S" class="center">Stop</button><button data-servo="R" class="right">Right</button>
            <button data-servo="D" class="down">Down</button>
          </div>
        </section>
      </main>
      <footer>Smart Robotic Car Controller</footer>
    </div>
    <script>const byId = (id) => document.getElementById(id);
let deferredInstallPrompt = null;
const isInstalledApp = () =>
  matchMedia("(display-mode: standalone)").matches || navigator.standalone === true;
const isIosDevice = () => /iphone|ipad|ipod/i.test(navigator.userAgent);
const hideInstallPrompt = () => {
  byId("installPrompt").hidden = true;
  document.body.classList.remove("install-prompt-open");
};
const showInstallPrompt = () => {
  if (isInstalledApp() || localStorage.getItem("installPromptSeen")) return;
  if (isIosDevice()) {
    byId("installMessage").textContent =
      "Tap Share, then choose Add to Home Screen to install the controller.";
    byId("installApp").textContent = "Got it";
  } else if (!window.isSecureContext) {
    byId("installMessage").textContent =
      "Open your browser menu and choose Add to Home screen. Native installation requires a secure HTTPS connection.";
    byId("installApp").textContent = "Got it";
  }
  byId("installPrompt").hidden = false;
  document.body.classList.add("install-prompt-open");
};
addEventListener("beforeinstallprompt", (event) => {
  event.preventDefault();
  deferredInstallPrompt = event;
  byId("installMessage").textContent =
    "Install the controller for quick access and a full-screen app experience.";
  byId("installApp").textContent = "Install app";
});
addEventListener("appinstalled", () => {
  localStorage.setItem("installPromptSeen", "installed");
  hideInstallPrompt();
  deferredInstallPrompt = null;
});
addEventListener("DOMContentLoaded", () => setTimeout(showInstallPrompt, 400));
byId("dismissInstall").onclick = () => {
  localStorage.setItem("installPromptSeen", "dismissed");
  hideInstallPrompt();
};
byId("installApp").onclick = async () => {
  if (!deferredInstallPrompt) {
    localStorage.setItem("installPromptSeen", "instructions-shown");
    hideInstallPrompt();
    return;
  }
  deferredInstallPrompt.prompt();
  const choice = await deferredInstallPrompt.userChoice;
  if (choice.outcome === "accepted")
    localStorage.setItem("installPromptSeen", "installed");
  hideInstallPrompt();
  deferredInstallPrompt = null;
};
if ("serviceWorker" in navigator) {
  addEventListener("load", () =>
    navigator.serviceWorker.register("/sw.js").catch(() => {}),
  );
}
const send = (action, data = {}) =>
  fetch("/api/command", {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({ action, ...data }),
  });
const requireOk = async (response) => {
  if (response.ok) return response;
  throw new Error((await response.text()) || "Controller rejected the request");
};
const readStatus = () => fetch("/api/status").then(requireOk).then((r) => r.json());
const showControlError = (error) =>
  alert(error instanceof Error ? error.message : "Controller request failed");
const drive = (command) =>
  send("drive", { command, speed: +byId("speed").value });
const servo = (command) => send("servo", { command });
byId("setMode").onclick = () => send("mode", { value: +byId("mode").value });
byId("arm").onclick = () => send("arm");
byId("disarm").onclick = () => send("disarm");
byId("estop").onclick = () => send("estop");
byId("reset").onclick = () => send("reset-estop");
byId("home").onclick = () => send("home").then(requireOk).catch(showControlError);
byId("speed").oninput = (e) =>
  (byId("speedValue").textContent = e.target.value);
document.querySelectorAll("[data-drive]").forEach((button) => {
  button.onpointerdown = () => drive(button.dataset.drive);
  button.onpointerup =
    button.onpointercancel =
    button.onpointerleave =
      () => drive("S");
});
document.querySelectorAll("[data-servo]").forEach((button) => {
  button.onpointerdown = () => servo(button.dataset.servo);
  button.onpointerup =
    button.onpointercancel =
    button.onpointerleave =
      () => servo("S");
});
const keys = {
  w: "F",
  arrowup: "F",
  s: "B",
  arrowdown: "B",
  a: "L",
  arrowleft: "L",
  d: "R",
  arrowright: "R",
  " ": "S",
};
onkeydown = (e) => {
  let c = keys[e.key.toLowerCase()];
  if (c && !e.repeat) drive(c);
};
onkeyup = (e) => {
  if (keys[e.key.toLowerCase()]) drive("S");
};
byId("camera").crossOrigin = "anonymous";
const stopStreamView = () => {
  stopDetection();
  byId("camera").removeAttribute("src");
};
byId("startStream").onclick = async () => {
  try {
    const state = await readStatus();
    if (state.servoActive &&
        !confirm("Servo is active. Turn off Servo and start Camera?")) return;
    await send("camera-power", { enabled: true }).then(requireOk);
    byId("camera").src = `http://${location.hostname}:81/stream`;
  } catch (error) {
    showControlError(error);
  }
};
byId("stopStream").onclick = async () => {
  stopStreamView();
  try {
    await send("camera-power", { enabled: false }).then(requireOk);
  } catch (error) {
    showControlError(error);
  }
};
byId("toggleServo").onclick = async () => {
  try {
    const state = await readStatus();
    const enabled = !state.servoActive;
    if (enabled && state.cameraActive &&
        !confirm("Camera is active. Turn off Camera and enable Servo?")) return;
    if (enabled)
      stopStreamView();
    await send("servo-power", { enabled }).then(requireOk);
  } catch (error) {
    showControlError(error);
  }
};
let cameraRotation = 0;
const updateCameraRotation = () => {
  const sideways = cameraRotation % 180 !== 0;
  byId("camera").style.transform =
    `rotate(${cameraRotation}deg) scale(${sideways ? 0.5625 : 1})`;
  byId("detectionOverlay").style.transform =
    `rotate(${cameraRotation}deg) scale(${sideways ? 0.5625 : 1})`;
  byId("rotationValue").textContent = `${cameraRotation}°`;
};
byId("rotateCamera").onclick = () => {
  cameraRotation = (cameraRotation + 90) % 360;
  updateCameraRotation();
};
byId("fullScreen").onclick = () =>
  byId("cameraViewport").requestFullscreen();
byId("rotateScreen").onclick = async () => {
  const orientation = screen.orientation;
  if (!orientation || typeof orientation.lock !== "function") {
    byId("rotationStatus").textContent =
      "Screen rotation is not supported by this browser. Enable device auto-rotate.";
    byId("rotateScreen").textContent = "Use auto-rotate";
    return;
  }
  const target = matchMedia("(orientation: landscape)").matches
    ? "portrait-primary"
    : "landscape-primary";
  try {
    if (!document.fullscreenElement && document.documentElement.requestFullscreen) {
      await document.documentElement.requestFullscreen();
    }
    await orientation.lock(target);
    byId("rotationStatus").textContent = `Screen changed to ${target.startsWith("landscape") ? "landscape" : "portrait"}.`;
  } catch {
    byId("rotationStatus").textContent =
      "The browser blocked screen rotation. Enable device auto-rotate.";
    byId("rotateScreen").textContent = "Use auto-rotate";
  }
};
byId("cameraResolution").onchange = (event) => {
  const resolution = event.target.value;
  const previousResolution = event.target.dataset.current;
  event.target.disabled = true;
  send("camera-resolution", { resolution })
    .then((response) => {
      if (!response.ok) throw new Error("Resolution rejected");
      event.target.dataset.current = resolution;
    })
    .catch(() => (event.target.value = previousResolution))
    .finally(() => (event.target.disabled = false));
};
byId("cameraResolution").dataset.current = byId("cameraResolution").value;

const processingCanvas = document.createElement("canvas");
const processingContext = processingCanvas.getContext("2d", { willReadFrequently: true });
const overlay = byId("detectionOverlay");
const overlayContext = overlay.getContext("2d");
let detectionTimer = 0;
const minimumFoundConfidence = 50;
const parseColor = (hex) => [
  parseInt(hex.slice(1, 3), 16),
  parseInt(hex.slice(3, 5), 16),
  parseInt(hex.slice(5, 7), 16),
];
const clearDetectionOverlay = () => {
  overlay.width = byId("cameraViewport").clientWidth;
  overlay.height = byId("cameraViewport").clientHeight;
};
const drawDetection = (box, sourceWidth, sourceHeight, label) => {
  clearDetectionOverlay();
  const viewportWidth = overlay.width;
  const viewportHeight = overlay.height;
  const scale = Math.min(viewportWidth / sourceWidth, viewportHeight / sourceHeight);
  const offsetX = (viewportWidth - sourceWidth * scale) / 2;
  const offsetY = (viewportHeight - sourceHeight * scale) / 2;
  const x = offsetX + box.minX * scale;
  const y = offsetY + box.minY * scale;
  const width = (box.maxX - box.minX + 1) * scale;
  const height = (box.maxY - box.minY + 1) * scale;
  overlayContext.strokeStyle = "#22d3ee";
  overlayContext.lineWidth = 3;
  overlayContext.strokeRect(x, y, width, height);
  overlayContext.font = "700 13px system-ui";
  const textWidth = overlayContext.measureText(label).width + 12;
  overlayContext.fillStyle = "#083344dd";
  overlayContext.fillRect(x, Math.max(0, y - 25), textWidth, 24);
  overlayContext.fillStyle = "#67e8f9";
  overlayContext.fillText(label, x + 6, Math.max(17, y - 8));
};
const findComponents = (mask, width, height, colorScores) => {
  const components = [];
  const stack = new Int32Array(width * height);
  const neighbors = [-1, 1, -width, width];
  for (let start = 0; start < mask.length; start += 1) {
    if (mask[start] !== 1) continue;
    let stackSize = 1;
    stack[0] = start;
    mask[start] = 2;
    let area = 0, score = 0, minX = width, minY = height, maxX = 0, maxY = 0;
    while (stackSize) {
      const index = stack[--stackSize];
      const x = index % width;
      const y = (index / width) | 0;
      area += 1;
      score += colorScores[index];
      minX = Math.min(minX, x); maxX = Math.max(maxX, x);
      minY = Math.min(minY, y); maxY = Math.max(maxY, y);
      for (const offset of neighbors) {
        const next = index + offset;
        if (next < 0 || next >= mask.length || mask[next] !== 1) continue;
        if ((offset === -1 || offset === 1) && Math.abs((next % width) - x) !== 1) continue;
        mask[next] = 2;
        stack[stackSize++] = next;
      }
    }
    if (area >= 20) components.push({ area, score: score / area, minX, minY, maxX, maxY });
  }
  return components;
};
const analyzeFrame = () => {
  const image = byId("camera");
  if (!image.src || !image.naturalWidth || !image.complete) return;
  const sourceWidth = image.naturalWidth;
  const sourceHeight = image.naturalHeight;
  const processingScale = Math.min(1, 320 / sourceWidth);
  const width = Math.max(1, Math.round(sourceWidth * processingScale));
  const height = Math.max(1, Math.round(sourceHeight * processingScale));
  processingCanvas.width = width;
  processingCanvas.height = height;
  try {
    processingContext.drawImage(image, 0, 0, width, height);
    const pixels = processingContext.getImageData(0, 0, width, height).data;
    const [targetR, targetG, targetB] = parseColor(byId("targetColor").value);
    const tolerance = +byId("colorTolerance").value;
    const mask = new Uint8Array(width * height);
    const scores = new Uint8Array(width * height);
    for (let pixel = 0, index = 0; pixel < pixels.length; pixel += 4, index += 1) {
      const distance = Math.sqrt(
        (pixels[pixel] - targetR) ** 2 +
        (pixels[pixel + 1] - targetG) ** 2 +
        (pixels[pixel + 2] - targetB) ** 2,
      );
      if (distance <= tolerance) {
        mask[index] = 1;
        scores[index] = Math.round(100 * (1 - distance / Math.max(tolerance, 1)));
      }
    }
    const targetShape = byId("targetShape").value;
    const minimumSize = Math.max(5, +byId("targetSize").value || 5);
    const matches = findComponents(mask, width, height, scores)
      .map((component) => {
        const boxWidth = component.maxX - component.minX + 1;
        const boxHeight = component.maxY - component.minY + 1;
        const ratio = boxWidth / boxHeight;
        const fill = component.area / (boxWidth * boxHeight);
        const size = Math.round(Math.min(boxWidth, boxHeight) / processingScale);
        const shapeMatch = ratio >= 0.78 && ratio <= 1.28 &&
          (targetShape === "square" ? fill >= 0.82 : fill >= 0.48 && fill < 0.9);
        const idealFill = targetShape === "square" ? 1 : Math.PI / 4;
        const geometryScore = Math.max(0, 100 - Math.abs(fill - idealFill) * 180 - Math.abs(1 - ratio) * 100);
        return { ...component, size, fill, confidence: Math.round((component.score + geometryScore) / 2), shapeMatch };
      })
      .filter((component) =>
        component.shapeMatch &&
        component.size >= minimumSize &&
        component.confidence > minimumFoundConfidence,
      )
      .sort((a, b) => b.confidence - a.confidence || b.area - a.area);
    const result = byId("detectionResult");
    if (!matches.length) {
      clearDetectionOverlay();
      result.className = "detection-result";
      result.textContent = `No ${targetShape} over ${minimumFoundConfidence}% match quality found (minimum ${minimumSize} px).`;
      return;
    }
    const match = matches[0];
    const sourceBox = {
      minX: match.minX / processingScale, minY: match.minY / processingScale,
      maxX: match.maxX / processingScale, maxY: match.maxY / processingScale,
    };
    const label = `${targetShape} ${match.size}px`;
    drawDetection(sourceBox, sourceWidth, sourceHeight, label);
    result.className = "detection-result found";
    result.textContent = `${targetShape[0].toUpperCase() + targetShape.slice(1)} detected — ${match.size} px, ${match.confidence}% match quality.`;
  } catch {
    stopDetection();
    byId("detectionResult").textContent = "Detection cannot read the camera stream. Restart the stream and try again.";
  }
};
function stopDetection() {
  clearInterval(detectionTimer);
  detectionTimer = 0;
  clearDetectionOverlay();
  byId("detectionBadge").textContent = "Stopped";
  byId("detectionBadge").className = "detection-badge";
}
byId("startDetection").onclick = () => {
  if (!byId("camera").src) {
    byId("detectionResult").textContent = "Start the camera stream before detection.";
    return;
  }
  clearInterval(detectionTimer);
  byId("detectionBadge").textContent = "Active";
  byId("detectionBadge").className = "detection-badge active";
  analyzeFrame();
  detectionTimer = setInterval(analyzeFrame, 300);
};
byId("stopDetection").onclick = stopDetection;
byId("colorTolerance").oninput = (event) =>
  (byId("toleranceValue").textContent = event.target.value);
setInterval(() => send("heartbeat"), 250);
setInterval(
  () =>
    fetch("/api/status")
      .then((r) => r.json())
      .then((s) => {
        byId("connectionBadge").textContent = "Connected";
        byId("connectionBadge").className = "connection-badge online";
        byId("status").innerHTML = [
          ["Mode", s.mode, true],
          ["Safety", s.armed ? "ARMED" : "DISARMED", !s.armed],
          ["Front", `${s.front} cm`, true],
          ["Rear", `${s.rear} cm`, true],
          ["Motor", s.driver ? "ONLINE" : "OFFLINE", s.driver],
          ["Servo", s.servoActive ? (s.servo ? "ONLINE" : "ERROR") : "OFF", !s.servoActive || s.servo],
          ["Camera", s.cameraActive ? (s.camera ? "ONLINE" : "ERROR") : "OFF", !s.cameraActive || s.camera],
        ]
          .map(
            ([label, value, ok]) =>
              `<div class="status-item"><span>${label}</span><strong class="${ok ? "ok" : "error"}">${value}</strong></div>`,
          )
          .join("");
        byId("toggleServo").textContent = s.servoActive ? "Disable servo" : "Enable servo";
        byId("toggleServo").classList.toggle("primary", !s.servoActive);
        byId("home").disabled = !s.servoActive;
        document.querySelectorAll("[data-servo]").forEach((button) =>
          (button.disabled = !s.servoActive));
        byId("startStream").disabled = s.cameraActive;
        byId("stopStream").disabled = !s.cameraActive;
      })
      .catch(() => {
        byId("connectionBadge").textContent = "Disconnected";
        byId("connectionBadge").className = "connection-badge offline";
        byId("status").innerHTML =
          '<span class="status-message">Controller is disconnected</span>';
      }),
  500,
);
document.addEventListener("visibilitychange", () => {
  if (document.hidden) drive("S");
});
onbeforeunload = () => navigator.sendBeacon("/api/stop", "");
</script>
  </body>
</html>
)HTML";
const char WEB_MANIFEST[] PROGMEM=R"MANIFEST({
  "name": "Smart Robotic Car Controller",
  "short_name": "Robot Car",
  "id": "/",
  "description": "Local camera and driving controller for the Smart Robotic Car.",
  "lang": "en",
  "start_url": "/",
  "scope": "/",
  "display": "standalone",
  "display_override": ["window-controls-overlay", "standalone"],
  "orientation": "any",
  "categories": ["utilities", "education"],
  "prefer_related_applications": false,
  "background_color": "#07111f",
  "theme_color": "#07111f",
  "icons": [
    {
      "src": "/app-icon.svg",
      "sizes": "any",
      "type": "image/svg+xml",
      "purpose": "any maskable"
    }
  ]
}
)MANIFEST";
const char SERVICE_WORKER[] PROGMEM=R"SERVICE_WORKER(const CACHE_NAME = "robot-car-controller-v2";
const APP_SHELL = ["/", "/manifest.webmanifest", "/app-icon.svg"];

self.addEventListener("install", (event) => {
  event.waitUntil(caches.open(CACHE_NAME).then((cache) => cache.addAll(APP_SHELL)));
  self.skipWaiting();
});

self.addEventListener("activate", (event) => {
  event.waitUntil(
    caches
      .keys()
      .then((keys) =>
        Promise.all(keys.filter((key) => key !== CACHE_NAME).map((key) => caches.delete(key))),
      ),
  );
  self.clients.claim();
});

self.addEventListener("fetch", (event) => {
  const url = new URL(event.request.url);
  if (event.request.method !== "GET" || url.pathname.startsWith("/api/")) return;

  if (event.request.mode === "navigate") {
    event.respondWith(
      fetch(event.request)
        .then((response) => {
          const copy = response.clone();
          caches.open(CACHE_NAME).then((cache) => cache.put("/", copy));
          return response;
        })
        .catch(() => caches.match("/")),
    );
    return;
  }

  event.respondWith(caches.match(event.request).then((cached) => cached || fetch(event.request)));
});
)SERVICE_WORKER";
const char APP_ICON[] PROGMEM=R"ICON(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 512 512">
  <rect width="512" height="512" rx="112" fill="#07111f"/>
  <path d="M135 196h242l49 97v91H86v-91l49-97Z" fill="#17263a" stroke="#22d3ee" stroke-width="24" stroke-linejoin="round"/>
  <path d="M173 196l31-68h104l31 68" fill="none" stroke="#67e8f9" stroke-width="24" stroke-linecap="round" stroke-linejoin="round"/>
  <circle cx="167" cy="384" r="42" fill="#eef6ff" stroke="#07111f" stroke-width="18"/>
  <circle cx="345" cy="384" r="42" fill="#eef6ff" stroke="#07111f" stroke-width="18"/>
  <circle cx="168" cy="277" r="25" fill="#86efac"/>
  <circle cx="344" cy="277" r="25" fill="#86efac"/>
</svg>
)ICON";
