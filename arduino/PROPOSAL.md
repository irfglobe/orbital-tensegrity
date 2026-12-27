# Kisii Poly Water Robot Pilot

## Ask
15-minute meeting. One tank. Four weeks. Three students. No money at pilot stage.

## Problem
Tanks overflow unseen, run dry unseen, leak unseen, first rain carries roof dirt in.

## Guards built
- Level: ultrasonic, median of 5 readings, LOW under 25%
- Overflow: float switch independent of ultrasonic, plus 95% alert
- Leak: possible leak if level drops 10% in 1 hour
- First-flush: rain sensor diverts first 10 minutes, servo to tank after

## Proof already built
- Web simulator: tank slider, ultrasonic calculator, leak and float demo
- Arduino code: arduino/water_robot.ino, compile-tested
- Wiring, safety, BOM: arduino/README.md

## Four weeks
1. Bench test with HC-SR04, hand as water
2. Waterproof sensor on one tank, calibrate height
3. Float, rain sensor, servo diverter
4. Students present data, decide keep or remove

## Ownership
Students build and keep knowledge. Institution keeps device if pilot succeeds.

## Architecture: companion MCU pattern
Like automotive central compute: a small MCU guards safety while
the main system handles display and data.
- Safety layer (Arduino): level, float overflow, leak, servo. Works offline.
- Display layer (phone/web): simulator, history, alerts. Can fail safely.
Rule: no safety function depends on WiFi, phone, or cloud.
