/*
  Phase 3 - Project 6: Autonomous Obstacle Avoidance BOB
  Goal: Bob scans distance with HC-SR04 sonar eyes while walking.
        If an obstacle is < 15cm away, Bob stops, backs up, looks left & right, and turns away.
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  Serial.begin(9600);
  bob.init();
  bob.showExpression(EXP_NEUTRAL);
  bob.playSound(S_CONNECTION);
  delay(1000);
}

void loop() {
  float distance = bob.getDistanceCM();
  Serial.print("Sonar Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance < 18.0) {
    // Obstacle detected! Stop & panic
    bob.showExpression(EXP_SURPRISE);
    bob.playSound(S_SURPRISE);
    
    // Back up
    bob.walkBackward(2, 500);

    // Look around
    bob.showExpression(EXP_LOOK_LEFT);
    delay(300);
    bob.showExpression(EXP_LOOK_RIGHT);
    delay(300);

    // Turn Right to bypass wall
    bob.showExpression(EXP_ARROW_UP);
    bob.turnRight(3, 500);
  } else {
    // Path clear - keep marching
    bob.showExpression(EXP_HAPPY);
    bob.walkForward(1, 550);
  }
}
