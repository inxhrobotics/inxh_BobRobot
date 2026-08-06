/*
  ================================================================================
  INXH Robotics Bob Kit - Lesson 06: SW-520D Tilt Sensor Orientation Protection
  ================================================================================
  Educational Focus:
  - SW-520D is a metallic ball tilt switch that changes contact state when tilted.
  - Connected to Digital Pin 8 with internal pull-up resistor (INPUT_PULLUP).
  - Normal upright position = LOW (0). Tilted or fallen position = HIGH (1).
  - TUMBLED SAFETY SYSTEM: When Bob falls or tips over, he immediately triggers
    an Angry Alert face, plays an Alarm Siren, and stops motor movement!
  ================================================================================
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  Serial.begin(9600);
  delay(1000);

  Serial.println("=================================================");
  Serial.println("  LESSON 06: SW-520D TILT SENSOR SAFETY ALARM");
  Serial.println("  Tilt Bob sideways or upside down to trigger Alarm!");
  Serial.println("=================================================");

  bob.init();
  bob.showExpression(EXP_HAPPY);
}

void loop() {
  // Read SW-520D Tilt Sensor on Pin 8
  bool isTilted = bob.readTilt();

  if (isTilted) {
    Serial.println(">>> WARNING: ROBOT HAS FALLEN OR TILTED! Triggering Alarm!");
    
    // Display Angry / Alert Face
    bob.showExpression(EXP_ANGRY);
    
    // Play Warning Siren
    bob.playSound(S_ALARM);
    
    // Home legs safely to prevent servo damage
    bob.home();
    delay(500);
  } else {
    // Upright & Happy State
    bob.showExpression(EXP_HAPPY);
    delay(150);
  }
}
