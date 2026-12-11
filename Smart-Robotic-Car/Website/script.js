const byId = (id) => document.getElementById(id);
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
