/*
  ================================================================================
  INXH Robotics Bob Kit - Lesson 04: MAX7219 8x8 LED Matrix & Facial Expressions
  ================================================================================
  Educational Focus:
  - The MAX7219 controls an 8x8 grid of 64 red LEDs via serial SPI data.
  - LOW POWER INTENSITY (0x0A = 0x01) reduces power draw by 85%, eliminating USB resets!
  - MODE 1 is set so facial expressions render upright & un-mirrored with DIN/CS/CLK pins at the TOP.
  - Demonstrates: Neutral, Happy, Wink, Surprise, Heart, Sad, Angry, and Sleep expressions.
  ================================================================================
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  Serial.begin(9600);
  delay(1000);

  Serial.println("=================================================");
  Serial.println("  LESSON 04: MAX7219 LED MATRIX FACIAL EXPRESSIONS");
  Serial.println("=================================================");

  bob.init();
}

void loop() {
  Serial.println("\n1. Expression: Happy Face!");
  bob.showExpression(EXP_HAPPY);
  bob.playSound(S_HAPPY);
  delay(1500);

  Serial.println("2. Expression: Wink Eyes!");
  bob.showExpression(EXP_WINK);
  delay(1500);

  Serial.println("3. Expression: Surprised Eyes!");
  bob.showExpression(EXP_SURPRISE);
  bob.playSound(S_SURPRISE);
  delay(1500);

  Serial.println("4. Expression: Heart Eyes!");
  bob.showExpression(EXP_HEART);
  delay(1500);

  Serial.println("5. Expression: Sad Face");
  bob.showExpression(EXP_SAD);
  bob.playSound(S_SAD);
  delay(1500);

  Serial.println("6. Expression: Angry Face!");
  bob.showExpression(EXP_ANGRY);
  bob.playSound(S_ALARM);
  delay(1500);

  Serial.println("7. Expression: Sleeping Face (Zzz)");
  bob.showExpression(EXP_SLEEP);
  delay(2000);

  Serial.println("8. Expression: Neutral Face (Ready)");
  bob.showExpression(EXP_NEUTRAL);
  delay(3000);
}
