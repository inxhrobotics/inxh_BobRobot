/*
  Phase 1 - Project 7: LED Matrix - Text - Expressions - with Movement and Buzzer
  Goal: Combine movements, facial expressions on MAX7219, text, and sound effects.
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  bob.init();
  bob.playSound(S_CONNECTION);
  bob.showExpression(EXP_HAPPY);
  delay(1000);
}

void loop() {
  // Happy Expression & Forward Walk with Happy Sound
  bob.showExpression(EXP_HAPPY);
  bob.playSound(S_HAPPY);
  bob.walkForward(3, 500);
  delay(500);

  // Wink Expression & Moonwalk with Button Beep
  bob.showExpression(EXP_WINK);
  bob.playSound(S_BUTTON);
  bob.moonwalk(3, 500);
  delay(500);

  // Surprised Expression & Shake Leg
  bob.showExpression(EXP_SURPRISE);
  bob.playSound(S_SURPRISE);
  bob.shakeLeg(2, 300);
  delay(500);

  // Heart Expression & Dance
  bob.showExpression(EXP_HEART);
  bob.dance();
  delay(3000);
}
