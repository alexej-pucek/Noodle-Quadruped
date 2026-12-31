#include <cstdlib>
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
#include "console.h"

bool menuMode = false;
unsigned long holdUntil = 0;
static float stepTimeUi = static_cast<float>(stepTime);

void setMenuMode(bool enabled) {
    menuMode = enabled;
    if (menuMode) {
        menuWrite();
        Serial.println();
    } 
    else {
        holdUntil = millis() + 1000;
    }
}
PosNum bezierPos[9] = {
    {"P0x", &P0x },
    {"P1x", &P1x },
    {"P2x", &P2x },
    {"P3x", &P3x },
    {"P0z", &P0z },
    {"P1z", &P1z },
    {"P2z", &P2z },
    {"P3z", &P3z },
   {"stepTime", &stepTimeUi},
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
    
    Serial.print(ANSI_BOLD_CYAN "stepTime" ANSI_RESET ": ");
    Serial.print(ANSI_BOLD_GREEN);
    Serial.print(stepTime);
    Serial.println(ANSI_RESET);
}

bool readSerialtoBuffer(std::string& outLine){
    static std::string line;
    while (Serial.available() > 0){
        char c = Serial.read();
        if (c == '\r') continue;
        if (c == '\n'){
            if (menuMode) Serial.println();
            outLine = line;
            line.clear();
            return true;
        }
        if (menuMode) {
            if (c == '\b' || c == 127) {
                if (!line.empty()) {
                    line.pop_back();
                    Serial.print("\b \b");
                }
                continue;
            }
            Serial.print(c);
        }
        line += c;
    }
    return false;
}

void trim(std::string& input){
    size_t start = input.find_first_not_of(" \t");
    if (start == std::string::npos){
        input.clear();
        return;
    }
    size_t end = input.find_last_not_of(" \t");
    input.erase(end +1);
    input.erase(0, start);
}

void applyAssignment(std::string part) {
    trim(part);
    if (part.empty()) return;

    size_t eq = part.find('=');
    if (eq == std::string::npos) {
        Serial.println(ANSI_BOLD_RED " Error: applyAssignment() has failed." ANSI_RESET);
        return;
    }

    std::string key{part.substr(0, eq)};
    std::string value{part.substr(eq + 1)};
    trim(key);
    trim(value);

    if (key == "stepTime") {
        char* end = nullptr;
        unsigned long ms = std::strtoul(value.c_str(), &end, 10);
        if (end == value.c_str() || *end != '\0' || ms == 0) {
            Serial.println(ANSI_BOLD_RED "Error: invalid stepTime." ANSI_RESET);
            return;
        }
        stepTime = ms;
        holdUntil = millis() + 1000;
        return;
    }

    char* end = nullptr;
    float val = std::strtof(value.c_str(), &end);
    if (end == value.c_str() || *end != '\0' || !std::isfinite(val)) {
        Serial.println(ANSI_BOLD_RED "Error: applyAssignment has failed. (Conversion from string to float.)" ANSI_RESET);
        return;
    }

    for (auto& item : bezierPos) {
        if (item.name == key) {
            if (item.position != nullptr) {
                *item.position = val;
                holdUntil = millis() + 1000;
            }
            return;
        }
    }

    Serial.println(ANSI_BOLD_RED "Unknown key." ANSI_RESET);
}

void parseLine(const std::string& line){
    size_t start = 0;
    while(true){
        size_t comma = line.find(',', start);
        if( comma == std::string::npos ){
            applyAssignment(line.substr(start));
            break;
        }
        else {
            applyAssignment(line.substr(start, comma - start));
            start = comma + 1;
        }
        
    }
    
    menuWrite();
    Serial.println();
}