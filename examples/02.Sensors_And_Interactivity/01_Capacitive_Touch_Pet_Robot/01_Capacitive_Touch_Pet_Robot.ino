/*
  ================================================================================
  INXH Robotics Bob Kit - Lesson 05: TTP223 Capacitive Touch Virtual Pet Robot
  ================================================================================
  Educational Focus:
  - Capacitive touch sensors detect tiny electrical capacitance changes from human skin contact.
  - TTP223 Touch Switch is connected to Digital Pin A0.
  - Returns HIGH (1) when touched, and LOW (0) when released.
  - INTERACTIVE PET BEHAVIOR: Touching Bob's head triggers Heart Eyes, Happy Tunes,
    and a joyful Wiggle Dance!
  ================================================================================
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  Serial.begin(9600);
  delay(1000);

  Serial.println("=================================================");
  Serial.println("  LESSON 05: TTP223 TOUCH SENSOR VIRTUAL PET");
  Serial.println("  Touch Bob's head (Pin A0) to make him happy!");
  Serial.println("=================================================");

  bob.init();
  bob.showExpression(EXP_NEUTRAL);
}

void loop() {
  // Read TTP223 Touch Switch on Pin A0
  bool isTouched = bob.readTouch();

  if (isTouched) {
    Serial.println(">>> PETTING DETECTED! Bob is excited and happy!");
    
    // Step 1: Display Heart Eyes
    bob.showExpression(EXP_HEART);
    
    // Step 2: Play Happy Tune
    bob.playSound(S_HAPPY);
    
    // Step 3: Perform Wiggle Dance
    bob.tiptoe(2);
    bob.shakeLeg(2);
    
    // Return to Neutral Idle State
    bob.showExpression(EXP_NEUTRAL);
    delay(500);
  } else {
    // Idle state
    bob.showExpression(EXP_NEUTRAL);
    delay(100);
  }
}
