/*
  ================================================================================
  INXH Robotics Bob Kit - Lesson 03: Piezo Buzzer & Tone Sound Effects
  ================================================================================
  Educational Focus:
  - Piezo buzzers create sound when driven by Square Wave frequencies (Hz).
  - High pitch frequencies (e.g. 2000Hz) sound like chirps/beeps.
  - Low pitch frequencies (e.g. 300Hz) sound like sad or warning tones.
  - Explains how tone synthesis creates emotional robot personality sounds!
  ================================================================================
*/

#include <BobRobot.h>

BobRobot bob;

void setup() {
  Serial.begin(9600);
  delay(1000);

  Serial.println("=================================================");
  Serial.println("  LESSON 03: PIEZO BUZZER MUSIC & SOUND EFFECTS");
  Serial.println("=================================================");

  bob.init();
}

void loop() {
  Serial.println("\n-> Sound Effect: Connection Sound");
  bob.playSound(S_CONNECTION);
  delay(1500);

  Serial.println("-> Sound Effect: Happy Beeps!");
  bob.playSound(S_HAPPY);
  delay(1500);

  Serial.println("-> Sound Effect: Surprised Chirp!");
  bob.playSound(S_SURPRISE);
  delay(1500);

  Serial.println("-> Sound Effect: Sad Melody");
  bob.playSound(S_SAD);
  delay(1500);

  Serial.println("-> Sound Effect: Alarm Warning Siren!");
  bob.playSound(S_ALARM);
  delay(3000);
}
