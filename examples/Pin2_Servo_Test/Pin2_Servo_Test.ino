/*
  Pin 2 Servo Movement Test Sketch
  
  This sketch tests the servo connected to Digital Pin 2:
  1. Sets servo to 90 degrees (Center position) and holds for 3 seconds.
  2. Moves to 0 degrees and holds for 2 seconds.
  3. Moves to 90 degrees and holds for 1 second.
  4. Moves to 180 degrees and holds for 2 seconds.
  5. Repeats the cycle continuously so you can test full range of movement.
*/

#include <Servo.h>

const int SERVO_PIN = 2; // Servo connected to Pin 2
Servo testServo;

void setup() {
  Serial.begin(9600);
  Serial.println("--- Servo Pin 2 Test Program ---");

  // Attach servo to Pin 2
  testServo.attach(SERVO_PIN);

  // Step 1: Set to 90 degrees initial position
  Serial.println("Setting Servo to 90 degrees (Center)...");
  testServo.write(90);
  delay(3000); // Hold for 3 seconds to observe 90-degree alignment
}

void loop() {
  // Step 2: Move to 0 degrees
  Serial.println("Moving to 0 degrees...");
  // Smooth move from current position to 0 degrees
  for (int angle = 90; angle >= 0; angle--) {
    testServo.write(angle);
    delay(15); // Smooth speed
  }
  delay(2000); // Hold at 0 degrees for 2 seconds

  // Step 3: Move back to 90 degrees
  Serial.println("Moving back to 90 degrees...");
  for (int angle = 0; angle <= 90; angle++) {
    testServo.write(angle);
    delay(15);
  }
  delay(1000); // Hold at 90 degrees for 1 second

  // Step 4: Move to 180 degrees
  Serial.println("Moving to 180 degrees...");
  for (int angle = 90; angle <= 180; angle++) {
    testServo.write(angle);
    delay(15);
  }
  delay(2000); // Hold at 180 degrees for 2 seconds

  // Step 5: Return to 90 degrees before next cycle
  Serial.println("Returning to 90 degrees...");
  for (int angle = 180; angle >= 90; angle--) {
    testServo.write(angle);
    delay(15);
  }
  delay(2000); // Pause before repeating
}
