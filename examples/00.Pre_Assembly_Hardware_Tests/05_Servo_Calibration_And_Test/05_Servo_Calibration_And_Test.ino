/*
  ================================================================================
  INXH Robotics Bob Kit - Pre-Assembly Test 05: Servo Motors & 90° Homing Setup
  ================================================================================
  CRITICAL PRE-ASSEMBLY CALIBRATION NOTICE:
  - BEFORE screwing the servo horns or mounting the 3D-printed legs/feet, every
    servo shaft MUST be electronically homed to EXACTLY 90°!
  - If legs are attached when the servo is not at 90°, the robot will twist,
    strain its internal gears, and stumble during walking.
  
  Bob Kit 4-Servo Pin Mapping:
  --------------------------------------------------
  Servo Function         Signal Pin    Power (VCC)    Ground (GND)
  --------------------------------------------------
  1. Left Hip  (YL)      D2            5V (Ext/USB)   GND
  2. Right Hip (YR)      D3            5V (Ext/USB)   GND
  3. Left Foot (RL)      D4            5V (Ext/USB)   GND
  4. Right Foot (RR)     D5            5V (Ext/USB)   GND
  --------------------------------------------------
  * Wire Colors (Standard SG90):
    - Orange / Yellow = Signal (PWM)
    - Red             = Power (5V)
    - Brown / Black   = Ground (GND)
  * Note: You can test 1 single servo plugged into Pin 2, or all 4 servos together!
  ================================================================================
*/

#include <Servo.h>

const int PIN_YL = 2; // Left Hip
const int PIN_YR = 3; // Right Hip
const int PIN_RL = 4; // Left Foot
const int PIN_RR = 5; // Right Foot

Servo servoYL;
Servo servoYR;
Servo servoRL;
Servo servoRR;

void homeAllServos() {
  servoYL.write(90);
  servoYR.write(90);
  servoRL.write(90);
  servoRR.write(90);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println(F("================================================="));
  Serial.println(F("  INXH BOB PRE-ASSEMBLY TEST 05: SERVO HOMING"));
  Serial.println(F("================================================="));
  Serial.println(F("  Pin Connections:"));
  Serial.println(F("    Servo 1 (Left Hip  - YL) -> Pin 2"));
  Serial.println(F("    Servo 2 (Right Hip - YR) -> Pin 3"));
  Serial.println(F("    Servo 3 (Left Foot - RL) -> Pin 4"));
  Serial.println(F("    Servo 4 (Right Foot- RR) -> Pin 5"));
  Serial.println(F("================================================="));
  Serial.println(F("  *** STEP 1: HOMING LOCK (90°) ACTIVE ***"));
  Serial.println(F("  All servos are now held locked at 90°."));
  Serial.println(F("  Attach the plastic horns at right angles (perpendicular)"));
  Serial.println(F("  and fasten the center screws NOW."));
  Serial.println(F("================================================="));
  Serial.println(F("  SERIAL COMMANDS:"));
  Serial.println(F("    Type 'T' + Enter -> Run automated motion sweep test"));
  Serial.println(F("    Type 'H' + Enter -> Re-lock all servos at 90° Home"));
  Serial.println(F("    Type angle (e.g. '45', '90', '135') -> Test custom angle"));
  Serial.println(F("=================================================\n"));

  // Attach all 4 servo channels
  servoYL.attach(PIN_YL);
  servoYR.attach(PIN_YR);
  servoRL.attach(PIN_RL);
  servoRR.attach(PIN_RR);

  // Immediately lock all to 90° for assembly
  homeAllServos();
  Serial.println(F("-> All servos locked at 90°. Holding position..."));
}

void runSweepTest() {
  Serial.println(F("\n>>> STARTING SERVO SWEEP MOTION TEST <<<"));

  // Sweep 1: Gentle swing 90° -> 120° -> 60° -> 90°
  Serial.println(F("1. Testing Hip Servos (Pins 2 & 3)..."));
  for (int angle = 90; angle <= 120; angle++) {
    servoYL.write(angle);
    servoYR.write(180 - angle);
    delay(20);
  }
  delay(500);
  for (int angle = 120; angle >= 60; angle--) {
    servoYL.write(angle);
    servoYR.write(180 - angle);
    delay(20);
  }
  delay(500);
  for (int angle = 60; angle <= 90; angle++) {
    servoYL.write(angle);
    servoYR.write(180 - angle);
    delay(20);
  }
  delay(1000);

  // Sweep 2: Foot Servos (Pins 4 & 5)
  Serial.println(F("2. Testing Foot Servos (Pins 4 & 5)..."));
  for (int angle = 90; angle <= 120; angle++) {
    servoRL.write(angle);
    servoRR.write(angle);
    delay(20);
  }
  delay(500);
  for (int angle = 120; angle >= 60; angle--) {
    servoRL.write(angle);
    servoRR.write(angle);
    delay(20);
  }
  delay(500);
  for (int angle = 60; angle <= 90; angle++) {
    servoRL.write(angle);
    servoRR.write(angle);
    delay(20);
  }
  delay(1000);

  Serial.println(F("3. Sweep test complete. Re-locking all servos to 90° Home.\n"));
  homeAllServos();
}

void loop() {
  // Check for incoming user commands via Serial Monitor
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    input.toUpperCase();

    if (input == "T") {
      runSweepTest();
    } else if (input == "H") {
      Serial.println(F("-> Re-homing all servos to 90°..."));
      homeAllServos();
    } else if (input.length() > 0) {
      int customAngle = input.toInt();
      if (customAngle >= 0 && customAngle <= 180) {
        Serial.print(F("-> Moving all servos to custom angle: "));
        Serial.print(customAngle);
        Serial.println(F("°"));
        servoYL.write(customAngle);
        servoYR.write(customAngle);
        servoRL.write(customAngle);
        servoRR.write(customAngle);
      } else {
        Serial.println(F("-> Invalid angle. Please enter an angle between 0 and 180."));
      }
    }
  }

  // Periodic reminder every 5 seconds
  static unsigned long lastNotice = 0;
  if (millis() - lastNotice > 5000) {
    lastNotice = millis();
    Serial.println(F("[Holding 90°] Ready for leg horn assembly. Type 'T' to run test sweep."));
  }
}
