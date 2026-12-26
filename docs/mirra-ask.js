// Mirra Ask v1: mamma gate, local only, no secrets
function mirraAsk() {
  const q = document.getElementById("mirra-q").value.toLowerCase();
  const out = document.getElementById("mirra-a");
  let topic = "other", answer = "";
  if (!q.trim()) { out.innerHTML = "<b>Ask one thing.</b><br>Try: Kisii water tank"; return; }
  if (/kisii|water|tank|gutter|rain/.test(q)) {
    topic = "kisii_water";
    answer = "<b>Kisii Poly Water Robot</b><br>One tank. Four weeks. Three students.<br>Guards: level, overflow, first-flush, leak.<br>No money at pilot stage.<br><b>One step today:</b> 15-minute meeting.";
  } else if (/arduino|robot|contest|competition/.test(q)) {
    topic = "arduino_robot";
    answer = "<b>Arduino Robot Contest</b><br>Not broke, not flashy. Dignity first.<br>Target: All Polytechnics and TVET institutions around Africa, with Universities and informal sector. Utility first, starting in Kenya.<br>First pilot: Water Robot, Kenya first.<br>Guards: tank level, first-flush, leak, gutter blockage.<br>Parts: Arduino, ultrasonic sensor, float switch, servo, buzzer, LED.<br>Status: Proposal sent to Kisii Poly, awaiting 15-minute meeting.<br>Built: tank simulator on this page + Arduino code in repo arduino/water_robot.ino<br><b>One step today:</b> Choose one institution and one tank to guard. That is done for today.";
  } else if (/family|duty|visit|land|money/.test(q)) {
    topic = "family_duty";
    answer = "<b>Family Duty</b><br>Land, money, visit: name one, cost it, date it.<br><b>One step today:</b> Write the one duty and its cost.";
  } else {
    answer = "<b>Mirra heard you.</b><br>Name the topic: land, trees, family, Arduino robot, Minto.<br><b>One step today:</b> Write it in one sentence.";
  }
  out.innerHTML = answer;
  if (window.MirraSignals) MirraSignals.send("en", topic, "ask");
}
