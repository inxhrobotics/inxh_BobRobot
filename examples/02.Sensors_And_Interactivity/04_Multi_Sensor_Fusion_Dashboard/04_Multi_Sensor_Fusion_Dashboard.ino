/*
  ================================================================================
  INXH Robotics Bob Kit - Lesson 08: Multi-Sensor Fusion & Telemetry Dashboard
  ================================================================================
  Educational Focus:
  - Demonstrates Sensor Fusion: Reading Touch, Tilt, and Ultrasonic Sonar sensors
    concurrently in a single non-blocking loop.
  - Displays real-time diagnostic telemetry in the Arduino Serial Monitor (9600 baud).
  - Teaches priority state handling:
      1. Priority 1 (Tilt): Fall Protection Alarm Siren + Angry Face
      2. Priority 2 (Touch): Petting Reaction + Heart Eyes + Sound
      3. Priority 3 (Sonar): Distance Reaction
  ================================================================================
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  Serial.begin(9600);
  delay(1000);

  Serial.println("=================================================");
  Serial.println("  LESSON 08: MULTI-SENSOR FUSION TELEMETRY");
  Serial.println("=================================================");

  bob.init();
  bob.showExpression(EXP_NEUTRAL);
}

void loop() {
  bool isTouched = bob.readTouch();
  bool isTilted  = bob.readTilt();
  float dist     = bob.getDistanceCM();

  // Print Telemetry Line to Serial Monitor
  Serial.print("[TOUCH]: ");
  Serial.print(isTouched ? "ACTIVE (TOUCHED) | " : "IDLE             | ");

  Serial.print("[TILT]: ");
  Serial.print(isTilted ? "TILTED (FALLEN!) | " : "UPRIGHT (OK)     | ");

  Serial.print("[SONAR]: ");
  if (dist > 0 && dist < 400.0) {
    Serial.print(dist, 1);
    Serial.println(" cm");
  } else {
    Serial.println("CLEAR");
  }

  // Multi-Sensor Priority Logic
  if (isTilted) {
    bob.showExpression(EXP_ANGRY);
    bob.playSound(S_ALARM);
  }
  else if (isTouched) {
    bob.showExpression(EXP_HEART);
    bob.playSound(S_HAPPY);
    delay(400);
  }
  else if (dist > 0 && dist < 15.0) {
    bob.showExpression(EXP_SURPRISE);
  }
  else {
    bob.showExpression(EXP_NEUTRAL);
  }

  delay(200);
}
