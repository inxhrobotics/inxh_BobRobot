/*
  Left Ankle Servo (Pin 4) Diagnostic Test Sketch
  
  Goal:
  Diagnose and test the Left Ankle servo (Roll Left - RL) connected to Digital Pin 4.

  Test Steps:
  1. Sets servo to 90 degrees (Center) and holds for 3 seconds.
  2. Slowly sweeps to 45 degrees, holds for 2 seconds.
  3. Sweeps to 135 degrees, holds for 2 seconds.
  4. Sweeps to 0 degrees and 180 degrees to test full mechanical range.
  5. Serial monitor provides live diagnostic logging.
*/

#include <Servo.h>

const int LEFT_ANKLE_PIN = 4; // Left Ankle Servo Signal Pin
Servo leftAnkleServo;

void setup() {
  Serial.begin(9600);
  delay(500);
  
  Serial.println("==================================================");
  Serial.println("  DIAGNOSTIC TEST: Left Ankle Servo (Pin 4)");
  Serial.println("==================================================");
  Serial.println("Checking servo attachment...");

  // Attach servo to Pin 4
  leftAnkleServo.attach(LEFT_ANKLE_PIN);

  // Step 1: Center position at 90 degrees
  Serial.println("\n[Step 1] Commanding 90 degrees (Center Baseline)...");
  Serial.println("--> Check if servo hums or moves to 90°");
  leftAnkleServo.write(90);
  delay(3000); // 3 second pause
}

void loop() {
  // Step 2: Move to 45 degrees
  Serial.println("\n[Step 2] Moving to 45 degrees (Tilt Left)...");
  for (int angle = 90; angle >= 45; angle--) {
    leftAnkleServo.write(angle);
    delay(20);
  }
  delay(2000);

  // Step 3: Move to 90 degrees
  Serial.println("[Step 3] Returning to 90 degrees...");
  for (int angle = 45; angle <= 90; angle++) {
    leftAnkleServo.write(angle);
    delay(20);
  }
  delay(1000);

  // Step 4: Move to 135 degrees (Tilt Right)
  Serial.println("[Step 4] Moving to 135 degrees (Tilt Right)...");
  for (int angle = 90; angle <= 135; angle++) {
    leftAnkleServo.write(angle);
    delay(20);
  }
  delay(2000);

  // Step 5: Return to 90 degrees
  Serial.println("[Step 5] Returning to 90 degrees...");
  for (int angle = 135; angle >= 90; angle--) {
    leftAnkleServo.write(angle);
    delay(20);
  }
  delay(1000);

  // Step 6: Full Sweep Test (0° to 180°)
  Serial.println("\n[Step 6] Full Sweep: 0 degrees...");
  leftAnkleServo.write(0);
  delay(2000);

  Serial.println("[Step 6] Full Sweep: 180 degrees...");
  leftAnkleServo.write(180);
  delay(2000);

  Serial.println("[Step 6] Resetting to 90 degrees center...");
  leftAnkleServo.write(90);
  delay(3000);
}
