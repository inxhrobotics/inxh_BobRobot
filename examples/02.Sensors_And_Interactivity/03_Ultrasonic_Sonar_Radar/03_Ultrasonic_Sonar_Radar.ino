/*
  ================================================================================
  INXH Robotics Bob Kit - Lesson 07: HC-SR04 Ultrasonic Sonar Distance Measurement
  ================================================================================
  Educational Focus:
  - HC-SR04 emits a 40kHz ultrasonic sound burst from the Transmitter (Trig Pin 10)
    and measures the time taken for the echo to bounce back to the Receiver (Echo Pin 9).
  - Speed of sound in air = 343 m/s (29.1 microseconds per centimeter).
  - Distance Formula: Distance (cm) = Echo Duration (us) / 58.0
  - DEMONSTRATES: Real-time obstacle detection and facial eye expression reactions!
  ================================================================================
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  Serial.begin(9600);
  delay(1000);

  Serial.println("=================================================");
  Serial.println("  LESSON 07: HC-SR04 ULTRASONIC SONAR RADAR");
  Serial.println("  Move your hand in front of Bob's sonar eyes!");
  Serial.println("=================================================");

  bob.init();
  bob.showExpression(EXP_NEUTRAL);
}

void loop() {
  // Measure distance in centimeters using HC-SR04 (Pins 9 & 10)
  float distanceCM = bob.getDistanceCM();

  Serial.print("Sonar Reading: ");
  if (distanceCM > 0 && distanceCM < 400.0) {
    Serial.print(distanceCM, 1);
    Serial.println(" cm");
  } else {
    Serial.println("Out of Range / Clear Way");
  }

  // Distance Reaction Logic
  if (distanceCM > 0 && distanceCM < 15.0) {
    Serial.println("  -> Object Very Close! Surprised Eyes & Chirp!");
    bob.showExpression(EXP_SURPRISE);
    bob.playSound(S_SURPRISE);
    delay(300);
  } 
  else if (distanceCM >= 15.0 && distanceCM < 30.0) {
    Serial.println("  -> Object Approaching! Happy Eyes!");
    bob.showExpression(EXP_HAPPY);
    delay(200);
  } 
  else {
    // Clear path
    bob.showExpression(EXP_NEUTRAL);
    delay(200);
  }
}
