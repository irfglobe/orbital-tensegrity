# Water Robot v1

## Parts
- Arduino Uno/Nano
- HC-SR04 for bench test only, NOT waterproof
- JSN-SR04T waterproof sensor for real tank
- Jumper wires, USB cable, power bank

## Wiring
| Sensor | Arduino |
| --- | --- |
| VCC | 5V |
| GND | GND |
| Trig | D9 |
| Echo | D10 |

## Test
1. Upload water_robot.ino
2. Open Serial Monitor, 9600 baud
3. Move hand toward sensor: distance falls, level % rises
4. Set TANK_H_CM to real tank height before install

## Safety
- Sensor above water, never submerged (HC-SR04)
- Keep Arduino dry, outside tank
- Low voltage only, no mains near water

## Outputs
| Part | Arduino |
| --- | --- |
| LED + 220 ohm resistor | D5 |
| Buzzer + | D6 |
| Buzzer - | GND |
LED on: LOW or OVERFLOW. Buzzer: 880Hz low, 440Hz overflow.

## Float switch (overflow guard)
| Part | Arduino |
| --- | --- |
| Float wire 1 | D7 |
| Float wire 2 | GND |
No resistor: INPUT_PULLUP. Test by shorting D7 to GND: FLOAT OVERFLOW.
If your float is opposite (NC), flip LOW to HIGH in code.

## First-flush diverter
| Part | Arduino |
| --- | --- |
| Rain sensor DO | D8 |
| Servo signal | D3 |
| Servo power | External 5V, common GND, not Arduino pin |
Rain starts: servo 0 deg divert 10 min, then 90 deg to tank.

## Bill of materials (fill actual price)
| Item | Qty | Shop | Price KES |
| --- | --- | --- | --- |
| Arduino Uno/Nano + USB cable | 1 |  |  |
| HC-SR04 (bench) | 1 |  |  |
| JSN-SR04T waterproof (tank) | 1 |  |  |
| Float switch | 1 |  |  |
| Rain sensor module | 1 |  |  |
| SG90 servo | 1 |  |  |
| Buzzer, LED, 220 ohm resistor | 1 each |  |  |
| Jumper wires, breadboard | 1 set |  |  |
| Waterproof box, cable glands | 1 |  |  |
| Power bank / 5V supply | 1 |  |  |
Total: ____ KES. Date: ____
