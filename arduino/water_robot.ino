// Water Robot v1: HC-SR04 tank level
const int TRIG = 9;
const int ECHO = 10;
const int LED = 5;
const int BUZZER = 6;
const float TANK_H_CM = 150.0;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
}

float readDistanceCm() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long us = pulseIn(ECHO, HIGH, 30000);
  if (us == 0) return -1; // no echo
  return us * 0.0343 / 2.0; // speed of sound, round trip
}

void loop() {
  float d = readDistanceCm();
  if (d < 0 || d > TANK_H_CM) {
    Serial.println("Check sensor"); digitalWrite(LED, HIGH);
  } else {
    int pct = round((TANK_H_CM - d) / TANK_H_CM * 100);
    Serial.print("Distance "); Serial.print(d);
    Serial.print("cm Level "); Serial.print(pct); Serial.println("%");
    digitalWrite(LED, pct < 25 || pct > 95 ? HIGH : LOW);
    if (pct < 25) { Serial.println("LOW"); tone(BUZZER, 880, 200); }
    else if (pct > 95) { Serial.println("OVERFLOW RISK"); tone(BUZZER, 440, 200); }
  }
  delay(2000);
}
