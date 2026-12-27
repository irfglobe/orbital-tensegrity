// Water Robot v1: HC-SR04 tank level
#include <Servo.h>
#include <avr/wdt.h>
const int TRIG = 9;
const int ECHO = 10;
const int LED = 5;
const int BUZZER = 6;
const int FLOAT_SW = 7;
const int RAIN = 8; // LOW = rain detected
const int SERVO_PIN = 3;
const unsigned long FIRST_FLUSH_MS = 600000UL; // 10 min
Servo diverter;
bool raining = false;
unsigned long rainStartMs = 0;
bool flushing = false;
const float TANK_H_CM = 150.0;
const unsigned long LEAK_WINDOW_MS = 3600000UL; // 1 hour
const int LEAK_DROP_PCT = 10;
int baselinePct = -1;
unsigned long baselineMs = 0;
int faultCount = 0;

void setup() {
  wdt_enable(WDTO_8S); // companion MCU: recover if hung
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(FLOAT_SW, INPUT_PULLUP);
  pinMode(RAIN, INPUT_PULLUP);
  diverter.attach(SERVO_PIN);
  diverter.write(90); // to tank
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
  wdt_reset();
  bool rainNow = digitalRead(RAIN) == LOW;
  if (rainNow && raining == false) { raining = true; flushing = true; rainStartMs = millis(); diverter.write(0); Serial.println("RAIN: first-flush diverting"); }
  if (rainNow == false && raining) { raining = false; flushing = false; diverter.write(90); }
  if (flushing && millis() - rainStartMs >= FIRST_FLUSH_MS) { flushing = false; diverter.write(90); Serial.println("First-flush done: to tank"); }
  if (digitalRead(FLOAT_SW) == LOW) { Serial.println("FLOAT OVERFLOW"); digitalWrite(LED, HIGH); tone(BUZZER, 440, 500); delay(2000); return; }
  float d = readMedianCm();
  if (d < 0 || d > TANK_H_CM) {
    faultCount++;
    Serial.println("Check sensor"); digitalWrite(LED, HIGH); tone(BUZZER, 220, 300);
    if (faultCount >= 3) { Serial.println("SENSOR FAULT: diverting to drain"); diverter.write(0); }
  } else {
    if (faultCount >= 3 && flushing == false) diverter.write(90);
    faultCount = 0;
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
