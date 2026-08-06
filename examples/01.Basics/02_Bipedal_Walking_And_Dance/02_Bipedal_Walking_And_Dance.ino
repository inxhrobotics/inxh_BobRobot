/*
  ================================================================================
  INXH Robotics Bob Kit - Lesson 02: Bipedal Walking & Dance Routines
  ================================================================================
  Educational Focus:
  - Bipedal robots shift their center of mass over one foot before swinging the other foot.
  - Ankle servos (RL, RR) tilt the body side to side (`65°` and `115°`).
  - Hip servos (YL, YR) push the robot forward or backward (`65°` and `115°`).
  - Demonstrates: Forward Walk, Backward Walk, Moonwalk, Tiptoe, and Leg Shake!
  ================================================================================
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  Serial.begin(9600);
  delay(1000);

  Serial.println("=================================================");
  Serial.println("  LESSON 02: BIPEDAL GAIT MOVEMENTS & DANCE");
  Serial.println("=================================================");

  bob.init();
  bob.home();
  delay(1500);
}

void loop() {
  Serial.println("\n1. Walking Forward (3 steps)...");
  bob.walkForward(3);
  delay(1000);

  Serial.println("2. Walking Backward (3 steps)...");
  bob.walkBackward(3);
  delay(1000);

  Serial.println("3. Moonwalk Dance Move...");
  bob.moonwalk(3);
  delay(1000);

  Serial.println("4. Tiptoe Balance Move...");
  bob.tiptoe(3);
  delay(1000);

  Serial.println("5. Leg Shake Move...");
  bob.shakeLeg(3);
  delay(2000);

  Serial.println("6. Full Celebration Dance Routine!");
  bob.dance();
  delay(4000);
}
