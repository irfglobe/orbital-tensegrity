function tankUpdate() {
  const v = Number(document.getElementById("tank-level").value);
  const out = document.getElementById("tank-out");
  let state = "FULL", color = "#7CFC9A";
  if (v < 25) { state = "LOW - check gutter and rain"; color = "#FF6B6B"; }
  else if (v < 60) { state = "OK - monitor"; color = "#FFD166"; }
  else if (v > 95) { state = "OVERFLOW RISK - check first-flush"; color = "#FF6B6B"; }
  out.innerHTML = "<b style='color:" + color + "'>" + v + "% " + state + "</b>";
}
