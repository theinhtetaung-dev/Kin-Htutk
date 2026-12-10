#pragma once
extern const char INDEX_HTML[] PROGMEM;
const char INDEX_HTML[] PROGMEM=R"HTML(<!doctype html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width,initial-scale=1">
  <title>Smart Robotic Car</title>
  <style>:root{color-scheme:dark;font:16px system-ui}body{background:#0f172a;color:#e2e8f0;max-width:960px;margin:auto;padding:16px}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(260px,1fr));gap:14px}section{background:#1e293b;padding:16px;border-radius:14px;box-shadow:0 6px 20px #0004}button,select,input{font:inherit;padding:12px;margin:5px;border:0;border-radius:9px}button{background:#cbd5e1;color:#0f172a;touch-action:none}.danger{background:#dc2626;color:#fff;font-weight:700}.notice{color:#fbbf24}.pad{text-align:center}.pad button{min-width:76px}img{width:100%;min-height:180px;background:#000;border-radius:8px}label{display:block;margin:8px 0}@media(max-width:520px){button{padding:14px 10px}body{padding:10px}}

</style>
</head>
<body>
  <h1>Smart Robotic Car</h1>
  <p class="notice">Local control only. Keep a physical power disconnect within reach.</p>
  <main>
    <section>
      <h2>System</h2>
      <p id="status">Connecting...</p>
      <select id="mode">
        <option value="1">Manual</option>
        <option value="2">Automatic</option>
        <option value="3">Web</option>
      </select>
      <button id="setMode">Set mode</button>
      <button id="arm">Arm</button>
      <button id="disarm">Disarm</button>
      <button id="estop" class="danger">Emergency stop</button>
      <button id="reset">Reset stop</button>
    </section>
    <section>
      <h2>Drive</h2>
      <label>Speed: <output id="speedValue">120</output><input id="speed" type="range" min="0" max="255" value="120"></label>
      <div class="pad">
        <button data-drive="F">Forward</button><br>
        <button data-drive="L">Left</button>
        <button data-drive="S">Stop</button>
        <button data-drive="R">Right</button><br>
        <button data-drive="B">Back</button>
      </div>
    </section>
    <section>
      <h2>Servo control</h2>
      <div class="pad">
        <button data-servo="U">Up</button><br>
        <button data-servo="L">Left</button>
        <button data-servo="S">Stop</button>
        <button data-servo="R">Right</button><br>
        <button data-servo="D">Down</button>
      </div>
      <button id="home">Home</button>
    </section>
    <section>
      <h2>Fixed live camera</h2>
      <img id="camera" alt="Camera connection is not active">
      <button id="startStream">Start stream</button>
      <button id="stopStream">Stop stream</button>
      <button id="fullScreen">Full screen</button>
    </section>
  </main>
  <script>const byId=id=>document.getElementById(id);const send=(action,data={})=>fetch('/api/command',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({action,...data})});const drive=command=>send('drive',{command,speed:+byId('speed').value});const servo=command=>send('servo',{command});byId('setMode').onclick=()=>send('mode',{value:+byId('mode').value});byId('arm').onclick=()=>send('arm');byId('disarm').onclick=()=>send('disarm');byId('estop').onclick=()=>send('estop');byId('reset').onclick=()=>send('reset-estop');byId('home').onclick=()=>send('home');byId('speed').oninput=e=>byId('speedValue').textContent=e.target.value;document.querySelectorAll('[data-drive]').forEach(button=>{button.onpointerdown=()=>drive(button.dataset.drive);button.onpointerup=button.onpointercancel=button.onpointerleave=()=>drive('S')});document.querySelectorAll('[data-servo]').forEach(button=>{button.onpointerdown=()=>servo(button.dataset.servo);button.onpointerup=button.onpointercancel=button.onpointerleave=()=>servo('S')});const keys={w:'F',arrowup:'F',s:'B',arrowdown:'B',a:'L',arrowleft:'L',d:'R',arrowright:'R',' ':'S'};onkeydown=e=>{let c=keys[e.key.toLowerCase()];if(c&&!e.repeat)drive(c)};onkeyup=e=>{if(keys[e.key.toLowerCase()])drive('S')};byId('startStream').onclick=()=>byId('camera').src=`http://${location.hostname}:81/stream`;byId('stopStream').onclick=()=>byId('camera').removeAttribute('src');byId('fullScreen').onclick=()=>byId('camera').requestFullscreen();setInterval(()=>send('heartbeat'),250);setInterval(()=>fetch('/api/status').then(r=>r.json()).then(s=>byId('status').innerHTML=`Mode: ${s.mode} | ${s.armed?'ARMED':'DISARMED'}<br>Front: ${s.front} cm | Rear: ${s.rear} cm<br>Motor: ${s.driver?'ONLINE':'OFFLINE'} | Servo: ${s.servo?'ONLINE':'OFFLINE'}<br>Camera: ${s.camera?'ONLINE':'ERROR'}`).catch(()=>byId('status').textContent='Disconnected'),500);document.addEventListener('visibilitychange',()=>{if(document.hidden)drive('S')});onbeforeunload=()=>navigator.sendBeacon('/api/stop','');
</script>
</body>
</html>
)HTML";
