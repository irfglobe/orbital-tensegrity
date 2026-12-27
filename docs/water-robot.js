function tankUpdate() {
  const v = Number(document.getElementById("tank-level").value);
  const out = document.getElementById("tank-out");
  let state = "FULL", color = "#7CFC9A";
  if (v < 25) { state = "LOW - check gutter and rain"; color = "#FF6B6B"; }
  else if (v < 60) { state = "OK - monitor"; color = "#FFD166"; }
  else if (v > 95) { state = "OVERFLOW RISK - check first-flush"; color = "#FF6B6B"; }
  out.innerHTML = "<b style='color:" + color + "'>" + v + "% " + state + "</b>";
}
function ultraCalc() {
  const h = Number(document.getElementById("tank-h").value);
  const d = Number(document.getElementById("ultra-d").value);
  if (!(h>0) || d<0 || d>h) { document.getElementById("ultra-out").textContent="Check numbers: distance must be 0 to tank height."; return; }
  let pct = Math.round((h - d) / h * 100);
  pct = Math.max(0, Math.min(100, pct));
  document.getElementById("tank-level").value = pct;
  tankUpdate();
  document.getElementById("ultra-out").textContent = "Depth " + (h-d) + "cm = " + pct + "%";
}
function leakSim() {
  const el = document.getElementById("tank-level");
  const before = Number(el.value);
  el.value = Math.max(0, before - 15);
  tankUpdate();
  document.getElementById("ultra-out").textContent = "POSSIBLE LEAK: " + before + "% to " + el.value + "% in 1 hour";
}
function floatSim() {
  document.getElementById("tank-out").innerHTML = "<b style='color:#FF6B6B'>FLOAT OVERFLOW</b>";
  document.getElementById("ultra-out").textContent = "Float switch closed: independent of ultrasonic.";
}
let faultCount = 0;
function faultSim() {
  faultCount++;
  const out = document.getElementById("tank-out");
  if (faultCount >= 3) {
    out.innerHTML = "<b style='color:#FF6B6B'>SENSOR FAULT: diverting to drain</b>";
    document.getElementById("ultra-out").textContent = "3 bad reads. Unknown tank must not fill. Float still guards.";
    faultCount = 0;
  } else {
    out.innerHTML = "<b style='color:#FFD166'>Check sensor (" + faultCount + "/3)</b>";
    document.getElementById("ultra-out").textContent = "No echo. Press again to simulate repeated failure.";
  }
}
