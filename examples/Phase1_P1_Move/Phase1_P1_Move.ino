/*
  Phase 1 - Project 1: Movement - Move
  Goal: Learn basic bipedal leg motion and homing positions.
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  bob.init(); // Initialize pins & home servos to 90 degrees
  bob.playSound(S_CONNECTION);
  delay(1000);
}

void loop() {
  // Walk forward 4 steps
  bob.walkForward(4, 600);
  delay(1000);

  // Walk backward 4 steps
  bob.walkBackward(4, 600);
  delay(1000);

  // Turn Left & Turn Right
  bob.turnLeft(2, 600);
  delay(500);
  bob.turnRight(2, 600);
  delay(2000);
}
