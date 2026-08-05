/*
  Phase 2 - Project 6: Tilt Sensor + Movement + Buzzer + LED Matrix
  Goal: Detect when Bob falls or is tilted upside down, triggering alarm & dizzy face.
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  bob.init();
  bob.showExpression(EXP_NEUTRAL);
  bob.playSound(S_CONNECTION);
}

void loop() {
  if (bob.readTilt()) {
    // Bob fell or was tipped over!
    bob.showExpression(EXP_ANGRY);
    bob.playSound(S_ALARM);
    bob.bendLeft(1, 200);
    bob.bendRight(1, 200);
  } else {
    // Upright - normal walking routine
    bob.showExpression(EXP_HAPPY);
    bob.walkForward(1, 600);
    delay(500);
  }
}
