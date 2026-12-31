#pragma once

#include <string>

extern bool menuMode;
void setMenuMode(bool enabled);
extern unsigned long holdUntil;
struct PosNum {
    std::string name;
    float* position;
};

extern PosNum bezierPos[9];

void setMenuMode(bool enabled);
void menuWrite();
bool readSerialtoBuffer(std::string& outLine);
void parseLine(const std::string& line);