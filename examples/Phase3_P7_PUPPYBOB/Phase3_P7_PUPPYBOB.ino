/*
  Phase 3 - Project 7: PUPPY BOB (Ultimate Interactive Biped AI Companion)
  Goal: Merges all sensors:
        - Touch TTP223 -> Petting Bob (Happy sound + Dance + Heart Eyes)
        - Tilt SW-520D -> Tumble / Fallen warning (Angry face + Alarm)
        - Ultrasonic HC-SR04 -> Follow hand like a pet dog when distance 10-20cm, backup when < 10cm!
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
  // 1. Priority 1: Check Tilt Sensor (Fall / Tumble)
  if (bob.readTilt()) {
    bob.showExpression(EXP_ANGRY);
    bob.playSound(S_ALARM);
    delay(500);
    return;
  }

  // 2. Priority 2: Check Touch Sensor (Petting)
  if (bob.readTouch()) {
    bob.showExpression(EXP_HEART);
    bob.playSound(S_CUDDLY);
    bob.dance();
    bob.showExpression(EXP_HAPPY);
    return;
  }

  // 3. Priority 3: Ultrasonic Puppy Follow Mode
  float dist = bob.getDistanceCM();
  Serial.print("Puppy Sonar Distance: ");
  Serial.println(dist);

  if (dist > 8.0 && dist < 22.0) {
    // Owner's hand is close -> Walk towards hand like a happy puppy!
    bob.showExpression(EXP_HAPPY);
    bob.playSound(S_BUTTON);
    bob.walkForward(1, 450);
  } 
  else if (dist <= 8.0 && dist > 0) {
    // Too close -> Back up slightly!
    bob.showExpression(EXP_SURPRISE);
    bob.walkBackward(1, 450);
  } 
  else {
    // Idle / Idle wagging
    bob.showExpression(EXP_NEUTRAL);
    delay(100);
  }
}
