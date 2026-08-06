/*
  ================================================================================
  INXH Robotics Bob Kit - Lesson 01: Servo Motors & Leg Homing Calibration
  ================================================================================
  Educational Focus:
  - Servomotors use Pulse Width Modulation (PWM) to control shaft angles (0° to 180°).
  - Bob uses 4x SG90 9g Micro Servos:
      * Left Hip  (YL) on Pin 2
      * Right Hip (YR) on Pin 3
      * Left Ankle (RL) on Pin 4
      * Right Ankle (RR) on Pin 5
  - HARDWARE SAFETY CONSTRAINT:
      * Hip Servos (YL, YR) must be limited to 60° - 120° (90° ± 30°) so the ankle
        wires are never stretched or pulled tight!
  ================================================================================
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  Serial.begin(9600);
  delay(1000);

  Serial.println("=================================================");
  Serial.println("  LESSON 01: SERVO HOMING & ANGLE CALIBRATION");
  Serial.println("=================================================");
  Serial.println("  1. Setting all 4 leg servos to default 90° Home.");
  Serial.println("  2. Testing gentle hip swing within safe range (60° - 120°).");
  Serial.println("=================================================");

  // Initialize Bob Robot (Attaches servos & sets home position)
  bob.init();
  bob.home();
  delay(2000);
}

void loop() {
  Serial.println("\n-> Action: Homing all legs to 90°...");
  bob.home();
  delay(1500);

  Serial.println("-> Action: Gentle Left Hip Swing (105°)...");
  bob.setLegPositions(105, 90, 90, 90, 500);
  delay(1000);

  Serial.println("-> Action: Gentle Right Hip Swing (75°)...");
  bob.setLegPositions(75, 90, 90, 90, 500);
  delay(1000);

  Serial.println("-> Action: Gentle Ankle Balance Tilt...");
  bob.setLegPositions(90, 90, 115, 65, 500);
  delay(1000);

  Serial.println("-> Action: Homing back to 90°...");
  bob.home();
  delay(3000);
}
