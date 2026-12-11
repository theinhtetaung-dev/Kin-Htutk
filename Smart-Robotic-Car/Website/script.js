const byId = (id) => document.getElementById(id);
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
