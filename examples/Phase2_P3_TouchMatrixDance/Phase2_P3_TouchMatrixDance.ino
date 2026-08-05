/*
  Phase 2 - Project 3: Touch Sensor + Movement + Buzzer + LED Matrix
  Goal: Interactive Pet Robot - React to user touch on TTP223 sensor.
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  bob.init();
  bob.showExpression(EXP_NEUTRAL);
  bob.playSound(S_CONNECTION);
}

void loop() {
  // Check if touch sensor (TTP223) is activated by user's finger
  if (bob.readTouch()) {
    bob.showExpression(EXP_HAPPY);
    bob.playSound(S_HAPPY);
    bob.dance();
    bob.showExpression(EXP_NEUTRAL);
  } else {
    bob.showExpression(EXP_NEUTRAL);
    delay(50);
  }
}
