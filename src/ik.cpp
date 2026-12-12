#include <Arduino.h>
#include <cmath>
#define _USE_MATH_DEFINES
#include "ik.h"
#include "utils.h"
#include "colors.h"

const float d{34.0f}; // Y-axis Y rotation pivot point offset
const float b{10.0f}; // Y-axis Z rotation pivot point offset
const float L2{100.0f};
const float L3{130.0f};
const float L4{30.0f};
const float L8{14.3f};
const float s{2.0f * asinf(L8 / (2.0f * L4))};
const float L5{30.0f};
const float Sx{22.0f};
const float Sz{20.3f};
const float L7{40.0f};
const float L6{27.1f};
const float D_limit{170.0f};
const float O2_limit{70.0f};

ServoData servos{0.0f, 0.0f, 0.0f};

bool IKcalculation(float x, float z, float y){
    
    // Y Rotation Servo
    /*float a{atan2f((y + d), (z + b))};
    float h{sqrtf((y * y) + (z * z))};
    float O3 = a;*/

    // X, Z Rotation Servo1
    float h = z;
    float D{sqrtf((x*x) + (h*h))};
    if (D > D_limit) return false;
    float g{atan2f(h,x)};
    float i{arccosf(L2, D, (L3-L4))};
    float O1 = g + i;

    //X, Z Rotation Servo2
    float beta{arccosf(L2, (L3 - L4) , D)};
    float p{360 - radToDeg(beta + s + O1)};
    float Kx{ L5 * cosf(degToRad(p))};
    float Kz{ L5 * sinf(degToRad(p))};
    float E{sqrtf(sqrf(Kx - Sx) + sqrf(Kz - Sz))};
    float l{atan2f((Kz - Sz), std::abs(Kx - Sx))};
    float n{arccosf(L7, E, L6)};
    float O2 = l + n; 

    if (  std::isnan(radToDeg(O1)) || std::isnan(radToDeg(O2)) /*|| std::isnan(radToDeg(O3))*/ ) return false;
	if (radToDeg(O2) > O2_limit) return false;

    servos.servo1 = radToDeg(O1);
    servos.servo2 = radToDeg(O2);
    servos.servo3 = 0.0f;//radToDeg(O3);

    return true;

}



