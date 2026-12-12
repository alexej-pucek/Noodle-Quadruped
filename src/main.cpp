#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <cmath>
#define _USE_MATH_DEFINES
#include "ik.h"
#include "utils.h"
#include "lidar.h"
#include "gait.h"

unsigned long stepTime{1000}; //step length in milliseconds
float t{stepLength(stepTime)};
float P0x{50.0f}; // Step P0 Swing, Stance X-axis
float P1x{80.0f}; // Step P1 Swing X-axis
float P2x{-70.0f}; // Step P2 Swing X-axis
float P3x{-40.0f}; // Step P3 Swing, Stance X-axis
float P0z{160.0f}; // Step P0 Swing Z-axis
float P1z{93.33f}; // Step P1 Swing Z-axis
float P2z{93.33f}; // Step P2 Swing Z-axis
float P3z{160.0f}; // Step P3 Swing Z-axis
float SwX{};
float StX{};
float SwZ{};
float StZ{};
float SwY{0.0f};
float StY{0.0f};


void setup() {
  Serial.begin(115200);
	// Serial1.begin(115200, SERIAL_8N1, 5,4);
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
      80.0f  + servos.servo2,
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
	
	lidarloop();
	
	t = stepLength(stepTime);
	float diagA = phaseOffset(t, 0.0f); // Front Right + Back Left
  	float diagB = phaseOffset(t, 0.5f); // Front Left + Back Right

  	moveFrontRight(diagA);
  	moveBackLeft(diagA);

  	moveFrontLeft(diagB);
  	moveBackRight(diagB);
	
	/*if(t < 0.5f){
		Serial.println("Swing");
		float tB{t * 2.0f};
		SwX = bezierCurve(tB, P0x, P1x, P2x, P3x);
		SwZ = bezierCurve(tB, P0z, P1z, P2z, P3z);
		swing = {IKcalculation(SwX,SwZ, SwY)};
		if(swing == false){
			Serial.println("IK Error, O2 Limit reached, or D is too long.");
			Serial.print("Swing: ");
			Serial.print(SwX);
			Serial.print("   ");
			Serial.println(SwZ);
		}
		if(swing){
			
			// Front Right Leg
			Serial.println("Front Right Leg:");
			Serial.print("Swing: ");
			Serial.print(SwX);
			Serial.print("   ");
			Serial.println(SwZ);
			Serial.print("Swing Servo1: ");
			Serial.println( 160.0f - servos.servo1);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo1);
			setServoAngle(0, 160.0f - servos.servo1);
			Serial.print("Swing Servo2: ");
			Serial.println(150.0f - servos.servo2);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo2);
			setServoAngle(1,150.0f - servos.servo2);
			Serial.print("Swing Servo3: ");
			Serial.println(90.0f + servos.servo3);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo3);
			setServoAngle(2,90.0f + servos.servo3);
			
			// Front Left Leg
			Serial.println("Front Left Leg:");
			Serial.print("Swing: ");
			Serial.print(SwX);
			Serial.print("   ");
			Serial.println(SwZ);
			Serial.print("Swing Servo1: ");
			Serial.println(servos.servo1);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo1);
			setServoAngle(3, servos.servo1);
			Serial.print("Swing Servo2: ");
			Serial.println(servos.servo2);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo2);
			setServoAngle(4, servos.servo2);
			Serial.print("Swing Servo3: ");
			Serial.println( 80.0f + servos.servo3);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo3);
			setServoAngle(5,80.0f + servos.servo3);

			// Back Right Leg
			Serial.println("Back Right Leg:");
			Serial.print("Swing: ");
			Serial.print(SwX);
			Serial.print("   ");
			Serial.println(SwZ);
			Serial.print("Swing Servo1: ");
			Serial.println( 129.0f - servos.servo1);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo1);
			setServoAngle(6, 129.0f - servos.servo1);
			Serial.print("Swing Servo2: ");
			Serial.println(servos.servo2 + 80.0f);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo2);
			setServoAngle(7,servos.servo2 + 80.0f);
			Serial.print("Swing Servo3: ");
			Serial.println( 100.0f + servos.servo3);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo3);
			setServoAngle(8,100.0f + servos.servo3);

			// Back Left Leg
			Serial.println("Back Left Leg:");
			Serial.print("Swing: ");
			Serial.print(SwX);
			Serial.print("   ");
			Serial.println(SwZ);
			Serial.print("Swing Servo1: ");
			Serial.println(15.0f + servos.servo1);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo1);
			setServoAngle(9, 15.0f + servos.servo1);
			Serial.print("Swing Servo2: ");
			Serial.println(servos.servo2 + 30.0f);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo2);
			setServoAngle(10,servos.servo2 + 30.0f);
			Serial.print("Swing Servo3: ");
			Serial.println(70.0f + servos.servo3);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo3);
			setServoAngle(11,70.0f + servos.servo3);



		}

	}
	else if(t >= 0.5f){
		Serial.println("Stance");
		float tI{(t - 0.5f) * 2.0f};
		StX = linearInterpolation(tI,P3x, P0x);
		StZ = P0z;
		stance = {IKcalculation(StX, StZ, StY)};
		if(stance == false){
			Serial.println("IK Error, O2 Limit reached, or D is too long.");
			Serial.print("Stance: ");
			Serial.print(StX);
			Serial.print("   ");
			Serial.println(StZ);
		}
		if(stance){
			
			// Front Right Leg
			Serial.println("Front Right Leg:");
			Serial.print("Stance: ");
			Serial.print(StX);
			Serial.print("   ");
			Serial.println(StZ);
			Serial.print("Stance Servo1: ");
			Serial.println(160.0f - servos.servo1);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo1);
			setServoAngle(0, 160.0f - servos.servo1);
			Serial.print("Stance Servo2: ");
			Serial.println(150.0f - servos.servo2);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo2);
			setServoAngle(1,150.0f - servos.servo2);
			Serial.print("Stance Servo3: ");
			Serial.println(90.0f + servos.servo3);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo3);
			setServoAngle(2,90.0f + servos.servo3);

			// Front Left Leg
			Serial.println("Front Left Leg:");
			Serial.print("Stance: ");
			Serial.print(StX);
			Serial.print("   ");
			Serial.println(StZ);
			Serial.print("Stance Servo1: ");
			Serial.println(servos.servo1);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo1);
			setServoAngle(3, servos.servo1);
			Serial.print("Stance Servo2: ");
			Serial.println(servos.servo2);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo2);
			setServoAngle(4, servos.servo2);
			Serial.print("Stance Servo3: ");
			Serial.println(80.0f + servos.servo3);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo3);
			setServoAngle(5,80.0f + servos.servo3);

			// Back Right Leg
			Serial.println("Back Right Leg:");
			Serial.print("Stance: ");
			Serial.print(StX);
			Serial.print("   ");
			Serial.println(StZ);
			Serial.print("Stance Servo1: ");
			Serial.println(129.0f - servos.servo1);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo1);
			setServoAngle(6, 129.0f - servos.servo1);
			Serial.print("Stance Servo2: ");
			Serial.println(80.0f + servos.servo2);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo2);
			setServoAngle(7, 80.0f + servos.servo2);
			Serial.print("Stance Servo3: ");
			Serial.println(100.0 + servos.servo3);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo3);
			setServoAngle(8,100.0 + servos.servo3);

			// Back Left Leg
			Serial.println("Back Left Leg:");
			Serial.print("Stance: ");
			Serial.print(StX);
			Serial.print("   ");
			Serial.println(StZ);
			Serial.print("Stance Servo1: ");
			Serial.println(15.0f + servos.servo1);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo1);
			setServoAngle(9, 15.0f +  servos.servo1);
			Serial.print("Stance Servo2: ");
			Serial.println( 30.0f + servos.servo2);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo2);
			setServoAngle(10, 30.0f + servos.servo2);
			Serial.print("Stance Servo3: ");
			Serial.println(70.0f + servos.servo3);
			Serial.print(" RealAngle  IK angle: ");
			Serial.println(servos.servo3);
			setServoAngle(11,70.0f + servos.servo3);
		}
	}*/
}
