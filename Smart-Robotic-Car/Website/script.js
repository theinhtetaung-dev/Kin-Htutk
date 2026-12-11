const byId = (id) => document.getElementById(id);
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
byId("fullScreen").onclick = () => byId("camera").requestFullscreen();
setInterval(() => send("heartbeat"), 250);
setInterval(
  () =>
    fetch("/api/status")
      .then((r) => r.json())
      .then(
        (s) =>
          (byId("status").innerHTML =
            `Mode: ${s.mode} | ${s.armed ? "ARMED" : "DISARMED"}<br>Front: ${s.front} cm | Rear: ${s.rear} cm<br>Motor: ${s.driver ? "ONLINE" : "OFFLINE"} | Servo: ${s.servo ? "ONLINE" : "OFFLINE"}<br>Camera: ${s.camera ? "ONLINE" : "ERROR"}`),
      )
      .catch(() => (byId("status").textContent = "Disconnected")),
  500,
);
document.addEventListener("visibilitychange", () => {
  if (document.hidden) drive("S");
});
onbeforeunload = () => navigator.sendBeacon("/api/stop", "");
