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

unsigned long stepTime{500}; //step length in milliseconds
float t{stepLength(stepTime)};
float P0x{-40.0f}; // Step P0 Swing, Stance X-axis 50.0f
float P1x{-70.0f}; // Step P1 Swing X-axis 80.0f
float P2x{80.0f}; // Step P2 Swing X-axis -70.0f
float P3x{50.0f}; // Step P3 Swing, Stance X-axis -40.0f
float P0z{160.0f}; // Step P0 Swing Z-axis
float P1z{93.33f}; // Step P1 Swing Z-axis
float P2z{93.33f}; // Step P2 Swing Z-axis
float P3z{160.0f}; // Step P3 Swing Z-axis
float SwY{0.0f};
float StY{0.0f};


void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("ESP32 Connected");
  // lidarsetup();
  Wire.begin(4,5);
  pwm.begin();
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(SERVO_FREQUENCY);
  delay(10);
  for (int i{0}; i < 16; i++){
	pwm.setPWM(i, 0, 0);
  }
  delay(500);
  if (IKcalculation(0.0f, P0z, 0.0f)){
	float startAngles[12] = {
		// Front Right (0, 1, 2)
      160.0f - servos.servo1,
      150.0f - servos.servo2,
      90.0f  + servos.servo3,
      // Front Left (3, 4, 5)
      servos.servo1,
      servos.servo2,
      80.0f  + servos.servo3,
      // Back Right (6, 7, 8)
      129.0f - servos.servo1,
      85.0f  - servos.servo2,
      100.0f + servos.servo3,
      // Back Left (9, 10, 11)
      15.0f  + servos.servo1,
      30.0f  + servos.servo2,
      70.0f  + servos.servo3
	};

	for (int i{0}; i < 12; i++){
		setServoAngle(i, startAngles[i]);
		delay(200);
	}
  }
}

void loop() {
    std::string line;
    if (readSerialtoBuffer(line)) {
        if (line == "m" || line == "menu") {
            setMenuMode(true);
        } else if (line == "exit" || line == "run") {
            setMenuMode(false);
        } else {
            parseLine(line);
        }
    }

    lidarloop();
    if (millis() < holdUntil) return;

    t = stepLength(stepTime);
    float diagA = phaseOffset(t, 0.0f);
    float diagB = phaseOffset(t, 0.5f);

    moveFrontRight(diagA);
    moveBackLeft(diagA);
    moveFrontLeft(diagB);
    moveBackRight(diagB);
}