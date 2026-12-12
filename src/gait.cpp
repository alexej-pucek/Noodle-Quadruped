#include <Arduino.h>
#include <cmath>
#define _USE_MATH_DEFINES
#include "ik.h"
#include "utils.h"
#include "gait.h"


float stepLength(unsigned long stepTime){
    float phase{(millis() % stepTime) / (float)stepTime};
    return phase;
}

float bezierCurve(float t, float P0, float P1, float P2, float P3){
    float Pt0{(1.0f-t)*(1.0f-t)*(1.0f-t)*P0};
    float Pt1{3.0f*((1.0f-t)*(1.0f-t))*t*P1};
    float Pt2{3.0f*(1.0f-t)*(t*t)*P2};
    float Pt3{t*t*t*P3};
    return {Pt0 + Pt1 + Pt2 + Pt3};
}

float linearInterpolation(float t, float xstart, float xend){
    return xstart + (xend - xstart) * t;
}

float phaseOffset( float t, float offset){
    float result{ t + offset};
    if (result >= 1.0f) return (result - 1.0f);
    return result;
}

bool updateStep(float legPhase){
    float x{};
    float z{};
    float y{};
    float phase{};

    if(legPhase < 0.5f){
        float tB = legPhase * 2.0f;
         x = bezierCurve(tB, P0x, P1x, P2x, P3x);
         z = bezierCurve(tB, P0z, P1z, P2z, P3z);
         y = SwY;
         phase = 1.0f;
    }
    else if(legPhase >= 0.5f){
        float tI = (legPhase - 0.5f) * 2.0f;
         x = linearInterpolation(tI, P3x, P0x);
         z = P0z;
         y = StY;
         phase = 2.0f;
    }
    
   if(IKcalculation(x, z, y) == false){
    Serial.println("IK Error, O2 Limit reached, or D is too long.");
    if(phase == 1.0f) Serial.println("Phase: Swing");
    if(phase == 2.0f) Serial.println("Phase: Stance");
    Serial.print("X: ");
    Serial.print(x);
    Serial.print("   Z: ");
    Serial.print(z);
    Serial.print("   Y: ");
    Serial.println(y);
    return false;
   }
   
   else{
    if(phase == 1.0f) Serial.println("Phase: Swing");
    if(phase == 2.0f) Serial.println("Phase: Stance");
    Serial.print("X: ");
    Serial.print(x);
    Serial.print("   Z: ");
    Serial.print(z);
    Serial.print("   Y: ");
    Serial.println(y);
    return true;
   }

}

void applyLegServos(uint8_t ch1, uint8_t ch2, uint8_t ch3, float a1, float a2, float a3) {
    setServoAngle(ch1, a1);
    setServoAngle(ch2, a2);
    setServoAngle(ch3, a3);
}

void moveFrontRight(float legPhase) {
    if (!updateStep(legPhase)) return;
    applyLegServos(
        0, 1, 2,
        160.0f - servos.servo1,
        150.0f - servos.servo2,
        90.0f + servos.servo3
    );
}

void moveFrontLeft(float legPhase) {
    if (!updateStep(legPhase)) return;
    applyLegServos(
        3, 4, 5,
        servos.servo1,
        servos.servo2,
        80.0f + servos.servo3
    );
}

void moveBackRight(float legPhase) {
    if (!updateStep(legPhase)) return;
    applyLegServos(
        6, 7, 8,
        129.0f - servos.servo1,
        80.0f + servos.servo2,
        100.0f + servos.servo3
    );
}

void moveBackLeft(float legPhase) {
    if (!updateStep(legPhase)) return;
    applyLegServos(
        9, 10, 11,
        15.0f + servos.servo1,
        30.0f + servos.servo2,
        70.0f + servos.servo3
    );
}
