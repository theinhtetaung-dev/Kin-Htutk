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
button, select, input { font: inherit; }
button, select { min-height: 46px; }
button { border: 1px solid var(--border); border-radius: 12px; background: var(--surface-raised); color: var(--text); font-weight: 700; cursor: pointer; touch-action: none; -webkit-tap-highlight-color: transparent; }
button:active { background: #20344c; transform: scale(.98); }
button:focus-visible, select:focus-visible, input:focus-visible { outline: 3px solid var(--accent); outline-offset: 2px; }
.app-shell { width: min(100%, 1180px); margin: 0 auto; padding: max(18px, env(safe-area-inset-top)) 16px max(22px, env(safe-area-inset-bottom)); }
.app-header, .header-actions, .section-heading, .select-action, .system-actions, .camera-actions { display: flex; align-items: center; }
.app-header { justify-content: space-between; gap: 16px; margin-bottom: 12px; }
.header-actions { gap: 8px; }
.screen-rotation { min-height: 38px; padding: 0 12px; font-size: .75rem; }
.visually-hidden { position: absolute; width: 1px; height: 1px; overflow: hidden; clip: rect(0, 0, 0, 0); white-space: nowrap; clip-path: inset(50%); }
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
.system-card { grid-column: 1; }
.servo-card { grid-column: 2; }
.camera-viewport { position: relative; display: grid; place-items: center; width: 100%; aspect-ratio: 16 / 9; overflow: hidden; border: 1px solid #1e3a4b; border-radius: 14px; background: #020617; }
.camera-viewport img { position: relative; z-index: 1; display: block; width: 100%; height: 100%; object-fit: contain; transition: transform .2s ease; }
.camera-viewport img:not([src]) { display: none; }
.camera-placeholder { position: absolute; color: #52677d; font-size: .8rem; }
.camera-actions { flex-wrap: wrap; gap: 8px; margin-top: 10px; }
.camera-actions button { flex: 1 1 100px; padding: 0 12px; }
.resolution-row { display: grid; grid-template-columns: 1fr minmax(150px, 210px); align-items: center; gap: 12px; margin-top: 10px; }
.resolution-row label { color: var(--muted); font-size: .78rem; font-weight: 700; }
.primary { border-color: #0e7490; background: var(--accent-dark); color: #67e8f9; }
.success { border-color: #166534; background: var(--success-dark); color: #86efac; }
.danger { border-color: #991b1b; background: #b91c1c; color: #fff; }
.danger-soft { border-color: #7f1d1d; background: var(--danger-dark); color: #fca5a5; }
.compact { min-height: 38px; padding: 0 14px; font-size: .82rem; }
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
  main { grid-template-columns: 1fr; } .camera-card, .system-card { grid-column: auto; }
  section { border-radius: 16px; padding: 13px; } .status-grid { grid-template-columns: repeat(2, 1fr); }
}
@media (max-width: 860px) {
  main { grid-template-columns: 1fr; }
  .camera-card, .drive-card, .system-card, .servo-card { grid-column: auto; }
}
@media (max-width: 380px) {
  .header-actions { gap: 5px; }
  .screen-rotation { max-width: 88px; padding: 0 7px; font-size: .68rem; }
  .connection-badge { max-width: 94px; overflow: hidden; text-overflow: ellipsis; }
  .camera-actions button { flex-basis: 42%; }
  .resolution-row { grid-template-columns: 1fr; gap: 6px; }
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
  .drive-card { grid-column: 2; }
  .system-card { grid-column: 1; }
  .servo-card { grid-column: 2; }
  .section-heading { margin-bottom: 8px; }
  h2 { font-size: .95rem; }
  .camera-viewport { border-radius: 10px; }
  .camera-actions { flex-wrap: nowrap; gap: 5px; margin-top: 6px; }
  .camera-actions button { flex: 1 1 0; min-height: 40px; padding: 0 5px; font-size: .7rem; }
  .resolution-row { grid-template-columns: auto minmax(130px, 165px); gap: 8px; margin-top: 6px; }
  .resolution-row select { min-height: 40px; font-size: .75rem; }
  .speed-control input { margin-bottom: 8px; }
  .control-pad { grid-template: repeat(3, 48px) / repeat(3, minmax(0, 68px)); gap: 6px; }
  .control-pad button { min-height: 48px; font-size: .72rem; }
  footer { padding-top: 12px; }
}
@media (prefers-reduced-motion: reduce) { *, *::before, *::after { scroll-behavior: auto !important; transition: none !important; } }
</style>
  </head>
  <body>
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
            <output id="rotationValue" class="rotation-value">0°</output>
          </div>
          <div id="cameraViewport" class="camera-viewport">
            <img id="camera" alt="Camera connection is not active" />
            <span class="camera-placeholder">Camera stream is stopped</span>
          </div>
          <div class="camera-actions">
            <button id="startStream" class="primary">Start</button>
            <button id="stopStream">Stop</button>
            <button id="rotateCamera" aria-label="Rotate camera view 90 degrees">Rotate</button>
            <button id="fullScreen">Full screen</button>
          </div>
          <div class="resolution-row">
            <label for="cameraResolution">Camera resolution</label>
            <select id="cameraResolution">
              <option value="qvga">320 × 240</option>
              <option value="vga">640 × 480</option>
              <option value="svga">800 × 600</option>
              <option value="xga">1024 × 768</option>
            </select>
          </div>
        </section>
        <section class="drive-card">
          <div class="section-heading">
            <div><p class="eyebrow">MOVEMENT</p><h2>Driver control</h2></div>
            <output id="speedValue" class="speed-value">120</output>
          </div>
          <label class="speed-control" for="speed"><span>Speed</span><input id="speed" type="range" min="0" max="255" value="120" /></label>
          <div class="control-pad" aria-label="Drive controls">
            <button data-drive="F" class="up">Forward</button><button data-drive="L" class="left">Left</button>
            <button data-drive="S" class="center danger-soft">Stop</button><button data-drive="R" class="right">Right</button>
            <button data-drive="B" class="down">Back</button>
          </div>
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
            <button id="home" class="compact">Home</button>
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
const drive = (command) =>
  send("drive", { command, speed: +byId("speed").value });
const servo = (command) => send("servo", { command });
byId("setMode").onclick = () => send("mode", { value: +byId("mode").value });
byId("arm").onclick = () => send("arm");
byId("disarm").onclick = () => send("disarm");
byId("estop").onclick = () => send("estop");
byId("reset").onclick = () => send("reset-estop");
byId("home").onclick = () => send("home");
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
byId("startStream").onclick = () =>
  (byId("camera").src = `http://${location.hostname}:81/stream`);
byId("stopStream").onclick = () => byId("camera").removeAttribute("src");
let cameraRotation = 0;
const updateCameraRotation = () => {
  const sideways = cameraRotation % 180 !== 0;
  byId("camera").style.transform =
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
          ["Servo", s.servo ? "ONLINE" : "OFFLINE", s.servo],
          ["Camera", s.camera ? "ONLINE" : "ERROR", s.camera],
        ]
          .map(
            ([label, value, ok]) =>
              `<div class="status-item"><span>${label}</span><strong class="${ok ? "ok" : "error"}">${value}</strong></div>`,
          )
          .join("");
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
  "description": "Local camera and driving controller for the Smart Robotic Car.",
  "start_url": "/",
  "scope": "/",
  "display": "standalone",
  "orientation": "any",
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
const char SERVICE_WORKER[] PROGMEM=R"SERVICE_WORKER(const CACHE_NAME = "robot-car-controller-v1";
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
