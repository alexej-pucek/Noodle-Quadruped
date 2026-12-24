#pragma once

#include <string>

struct PosNum {
    std::string name;
    float* position;
};

extern PosNum bezierPos[8];

void menuWrite();
bool readSerialtoBuffer(std::string& outLine);
void parseLine(const std::string& line);