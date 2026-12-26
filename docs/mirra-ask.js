// Mirra Ask v1: mamma gate, local only, no secrets
function mirraAsk() {
  const q = document.getElementById("mirra-q").value.toLowerCase();
  const out = document.getElementById("mirra-a");
  let topic = "other", answer = "";
  if (/arduino|robot|contest|competition/.test(q)) {
    topic = "arduino_robot";
    answer = "<b>Arduino Robot Contest</b><br>Not broke, not flashy. Dignity first.<br>Target: ___<br>Saved so far: ___<br>Transport: ___<br>Food: ___<br>Respect gift: ___<br>Emergency: ___<br><b>One step today:</b> Write target and saved. That is done for today.";
  } else if (/family|duty|visit|land|money/.test(q)) {
    topic = "family_duty";
    answer = "<b>Family Duty</b><br>Land, money, visit: name one, cost it, date it.<br><b>One step today:</b> Write the one duty and its cost.";
  } else {
    answer = "<b>Mirra heard you.</b><br>Name the topic: land, trees, family, Arduino robot, Minto.<br><b>One step today:</b> Write it in one sentence.";
  }
  out.innerHTML = answer;
  if (window.MirraSignals) MirraSignals.send("en", topic, "ask");
}
