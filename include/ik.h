#pragma once
struct ServoData{
    float servo1;
    float servo2;
    float servo3;
};

bool IKcalculation(float x, float z, float y);

extern ServoData servos;