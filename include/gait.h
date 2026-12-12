#pragma once

extern float P0x; // Step P0 Swing, Stance X-axis
extern float P1x; // Step P1 Swing X-axis
extern float P2x; // Step P2 Swing X-axis
extern float P3x; // Step P3 Swing, Stance X-axis
extern float P0z; // Step P0 Swing Z-axis
extern float P1z; // Step P1 Swing Z-axis
extern float P2z; // Step P2 Swing Z-axis
extern float P3z; // Step P3 Swing Z-axis
extern float SwX;
extern float StX;
extern float SwZ;
extern float StZ;
extern float SwY;
extern float StY;

extern unsigned long stepTime; //step length in milliseconds
float stepLength(unsigned long stepTime);
float bezierCurve(float t, float P0, float P1, float P2, float P3);
float linearInterpolation(float t, float xstart, float xend);
float phaseOffset( float t, float offset);
void moveFrontRight(float legPhase);
void moveFrontLeft(float legPhase);
void moveBackLeft(float legPhase);
void moveBackRight(float legPhase);