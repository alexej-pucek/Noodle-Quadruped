#pragma once

#include <string>

extern bool menuMode;
void setMenuMode(bool enabled);
struct PosNum {
    std::string name;
    float* position;
};

extern PosNum bezierPos[8];

void menuWrite();
bool readSerialtoBuffer(std::string& outLine);
void parseLine(const std::string& line);