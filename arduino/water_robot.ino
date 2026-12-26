// Water Robot v1: HC-SR04 tank level
const int TRIG = 9;
const int ECHO = 10;
const int LED = 5;
const int BUZZER = 6;
const int FLOAT_SW = 7; // LOW = water at overflow float
const float TANK_H_CM = 150.0;
const unsigned long LEAK_WINDOW_MS = 3600000UL; // 1 hour
const int LEAK_DROP_PCT = 10;
int baselinePct = -1;
unsigned long baselineMs = 0;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(FLOAT_SW, INPUT_PULLUP);
}

float readDistanceCm() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long us = pulseIn(ECHO, HIGH, 30000);
  if (us == 0) return -1; // no echo
  return us * 0.0343 / 2.0; // speed of sound, round trip
}


float readMedianCm() {
  float v[5]; int n = 0;
  for (int i = 0; i < 5; i++) {
    float d = readDistanceCm();
    if (d > 0) v[n++] = d;
    delay(60);
  }
  if (n == 0) return -1;
  for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)
      if (v[j] < v[i]) { float t = v[i]; v[i] = v[j]; v[j] = t; }
  return v[n / 2];
}

void loop() {
  if (digitalRead(FLOAT_SW) == LOW) { Serial.println("FLOAT OVERFLOW"); digitalWrite(LED, HIGH); tone(BUZZER, 440, 500); delay(2000); return; }
  float d = readMedianCm();
  if (d < 0 || d > TANK_H_CM) {
    Serial.println("Check sensor"); digitalWrite(LED, HIGH);
  } else {
    int pct = round((TANK_H_CM - d) / TANK_H_CM * 100);
    Serial.print("Distance "); Serial.print(d);
    Serial.print("cm Level "); Serial.print(pct); Serial.println("%");
    if (baselinePct < 0) { baselinePct = pct; baselineMs = millis(); }
    else if (millis() - baselineMs >= LEAK_WINDOW_MS) {
      if (baselinePct - pct >= LEAK_DROP_PCT) { Serial.println("POSSIBLE LEAK"); tone(BUZZER, 660, 500); }
      baselinePct = pct; baselineMs = millis();
    }
    digitalWrite(LED, pct < 25 || pct > 95 ? HIGH : LOW);
    if (pct < 25) { Serial.println("LOW"); tone(BUZZER, 880, 200); }
    else if (pct > 95) { Serial.println("OVERFLOW RISK"); tone(BUZZER, 440, 200); }
  }
  delay(2000);
}
