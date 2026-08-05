/*
  Phase 1 - Project 2: Movement - Do and Dance
  Goal: Advanced leg maneuvers including moonwalk, tiptoe, leg shaking, and full dance routines.
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  bob.init();
  bob.playSound(S_HAPPY);
  delay(1000);
}

void loop() {
  // Execute moonwalk step
  bob.moonwalk(3, 500);
  delay(500);

  // Tiptoe step
  bob.tiptoe(4, 400);
  delay(500);

  // Shake leg
  bob.shakeLeg(3, 300);
  delay(500);

  // Perform full dance routine
  bob.dance();
  delay(3000);
}
