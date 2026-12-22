#include <array>
#include <string>
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <cmath>
#define _USE_MATH_DEFINES
#include "ik.h"
#include "utils.h"
#include "lidar.h"
#include "gait.h"
#include "colors.h"

struct PosNum {
    std::string name;
    float* position;
};

PosNum bezierPos[8] = {
    {"P0x ", &P0x },
    {"P1x ", &P1x },
    {"P2x ", &P2x },
    {"P3x ", &P3x },
    {"P0z ", &P0z },
    {"P1z ", &P1z },
    {"P2z ", &P2z },
    {"P3z ", &P3z },
};

void menuWrite(){
    for (auto& item : bezierPos){
    Serial.print(ANSI_BOLD_CYAN);
    Serial.print(item.name.c_str());
    Serial.print(ANSI_RESET);
    Serial.print(": ");
    Serial.print(ANSI_BOLD_GREEN);
    Serial.print(*item.position);
    Serial.print(ANSI_RESET);
    Serial.print(" | ");
    }
}

void readSerialtoBuffer(){
    if (Serial.available() > 0){
        std::string name = Serial.read();
        if (name == '\r') return;
        if (name == '\n')


    }

}