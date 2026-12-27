#!/bin/sh
set -e
D=$(mktemp -d)
echo 'struct Servo{void attach(int){} void write(int){}};' > $D/Servo.h
mkdir -p $D/avr
echo '#pragma once
#define WDTO_8S 9
inline void wdt_enable(int){}
inline void wdt_reset(){}' > $D/avr/wdt.h
cat > $D/mock.cpp << 'MOCK'
#include <cstdio>
#include <cmath>
using namespace std;
#define HIGH 1
#define LOW 0
#define OUTPUT 1
#define INPUT 0
#define INPUT_PULLUP 2
struct SerialT{void begin(int){} void print(const char*){} void print(float){} void print(int){} void println(const char*){} void println(){}} Serial;
void pinMode(int,int){} void digitalWrite(int,int){} int digitalRead(int){return 1;}
void delay(int){} void delayMicroseconds(int){} long pulseIn(int,int,long){return 1000;}
unsigned long millis(){return 0;} void tone(int,int,int){}
#include "water_robot.ino"
int main(){setup(); loop(); printf("COMPILE OK\n");}
MOCK
cp "$(dirname "$0")/water_robot.ino" $D/
g++ -std=c++17 -I $D -o $D/mock $D/mock.cpp && $D/mock
