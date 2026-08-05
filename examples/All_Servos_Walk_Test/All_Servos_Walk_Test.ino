/*
  All Servos Forward Walking Test Sketch (Corrected Direction)
  
  Pin Assignments:
  - Pin 2: Left Hip Servo  (YL) -> STRICT LIMIT: 60° to 120°
  - Pin 3: Right Hip Servo (YR) -> STRICT LIMIT: 60° to 120°
  - Pin 4: Left Ankle Servo (RL)-> Default 90°, tilts 65° to 115°
  - Pin 5: Right Ankle Servo(RR)-> Default 90°, tilts 65° to 115°

  Direction Fix:
  - Reversed hip swing angles (65° vs 115°) so that the robot moves FORWARD instead of backward.
*/

#include <Servo.h>

const int PIN_YL = 2; // Left Hip
const int PIN_YR = 3; // Right Hip
const int PIN_RL = 4; // Left Ankle / Foot
const int PIN_RR = 5; // Right Ankle / Foot

Servo servoYL, servoYR, servoRL, servoRR;

// Current servo angle positions
int posYL = 90, posYR = 90, posRL = 90, posRR = 90;

// Function to move all 4 servos smoothly with safe hip constraints
void moveServos(int targetYL, int targetYR, int targetRL, int targetRR, int durationMs) {
  // STRICT SAFETY CONSTRAINTS FOR HIPS (60° to 120°)
  targetYL = constrain(targetYL, 60, 120);
  targetYR = constrain(targetYR, 60, 120);
  
  // Safe limits for ankles
  targetRL = constrain(targetRL, 20, 160);
  targetRR = constrain(targetRR, 20, 160);

  int steps = durationMs / 10;
  if (steps <= 0) steps = 1;

  float stepYL = (targetYL - posYL) / (float)steps;
  float stepYR = (targetYR - posYR) / (float)steps;
  float stepRL = (targetRL - posRL) / (float)steps;
  float stepRR = (targetRR - posRR) / (float)steps;

  for (int i = 1; i <= steps; i++) {
    servoYL.write(posYL + stepYL * i);
    servoYR.write(posYR + stepYR * i);
    servoRL.write(posRL + stepRL * i);
    servoRR.write(posRR + stepRR * i);
    delay(10);
  }

  posYL = targetYL;
  posYR = targetYR;
  posRL = targetRL;
  posRR = targetRR;
}

void setup() {
  Serial.begin(9600);
  Serial.println("================================================");
  Serial.println("  Bob Biped FORWARD Walking Test (4 Servos)");
  Serial.println("  Direction reversed for forward progression");
  Serial.println("================================================");

  // Attach all 4 servos
  servoYL.attach(PIN_YL);
  servoYR.attach(PIN_YR);
  servoRL.attach(PIN_RL);
  servoRR.attach(PIN_RR);

  // Initial Home Position: 90° center
  Serial.println("Homing all servos to 90 degrees...");
  moveServos(90, 90, 90, 90, 1000);
  delay(2000);
}

void loop() {
  Serial.println("\n--- Step Cycle: Walking FORWARD ---");

  // Step 1: Tilt Right (Shift weight to right foot to lift left foot)
  Serial.println("1. Tilt Right...");
  moveServos(90, 90, 115, 115, 250);
  delay(50);

  // Step 2: Swing Left Hip Forward (65°)
  Serial.println("2. Swing Left Hip Forward (65°)...");
  moveServos(65, 65, 115, 115, 250);
  delay(50);

  // Step 3: Tilt Left (Shift weight to left foot to lift right foot)
  Serial.println("3. Tilt Left...");
  moveServos(65, 65, 65, 65, 250);
  delay(50);

  // Step 4: Swing Right Hip Forward (115°)
  Serial.println("4. Swing Right Hip Forward (115°)...");
  moveServos(115, 115, 65, 65, 250);
  delay(50);

  // Step 5: Return to Home (90° Center)
  Serial.println("5. Return to Center Home (90°)...");
  moveServos(90, 90, 90, 90, 300);
  delay(1200); // Pause before next step cycle
}
