#pragma once

#include <Arduino.h>
#include <Adafruit_PWMServoDriver.h>

#define SERVOMIN 110
#define SERVOMAX 510
#define SERVO_FREQUENCY 50

extern Adafruit_PWMServoDriver pwm;

extern bool swing;
extern bool stance;

void setServoAngle(uint8_t channel, int angle);
float radToDeg(float rad);
float degToRad(float deg);
float readFloat();
float clamp(float val);
float arccosf(float adj1, float adj2, float hyp);
float sqrf(float a);
void debugOutput(uint8_t phase, float x, float z, float y);