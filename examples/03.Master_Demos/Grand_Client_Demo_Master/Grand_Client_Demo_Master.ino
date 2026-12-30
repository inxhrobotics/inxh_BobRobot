/*
  ================================================================================
  INXH Robotics Bob Kit - GRAND CLIENT DEMO MASTER SKETCH
  ================================================================================
  Features:
  1. Zero Power-On Spike: Starts softly with LOW BRIGHTNESS (0x0A = 0x00) and no 64-LED power draw.
  2. Touch-Button Step Navigation (TTP223 on Pin 7):
     Every time the presenter touches the Touch Switch, Bob plays a chime, displays the 
     Large Experiment Number (1 to 8) on the LED matrix for 2 seconds, and runs that project!
  3. Interactive Pet Modes (Exp 5 & Exp 8):
     - 1st Touch -> Demonstrates Petting Routine (Heart Eyes + Happy Tune + Wiggle Dance)!
     - 2nd Touch -> Advances to the Next Experiment!
  ================================================================================
*/

#include <Arduino.h>
#include <Servo.h>

// Pin Assignments
const int PIN_YL     = 2;  // Left Hip
const int PIN_YR     = 3;  // Right Hip
const int PIN_RL     = 4;  // Left Ankle
const int PIN_RR     = 5;  // Right Ankle
const int BUZZER_PIN = 13;  // Piezo Buzzer
const int TOUCH_PIN  = A0;  // TTP223 Touch Switch
const int TILT_PIN   = 10;  // SW-520D Tilt Sensor
const int ECHO_PIN   = 9;  // HC-SR04 Echo
const int TRIG_PIN   = 8; // HC-SR04 Trig
const int DIN_PIN    = A3; // MAX7219 DIN
const int CS_PIN     = A2; // MAX7219 CS
const int CLK_PIN    = A1; // MAX7219 CLK

const int MATRIX_TRANSFORM_MODE = 1; // Mode 1 (Upright & un-mirrored with pins at TOP)

Servo servoYL, servoYR, servoRL, servoRR;
int posYL = 90, posYR = 90, posRL = 90, posRR = 90;

int currentExperiment = 0; // 0 = Idle, 1 to 8 = Experiments
volatile bool abortFlag = false; // Flag to break current motion when touched
bool exp5PetDone = false;        // Track if Exp 5 pet reaction has been demonstrated
bool exp8PetDone = false;        // Track if Exp 8 pet reaction has been demonstrated

// Forward Declarations
bool checkTouchPressed();
void playNumberAnnounceChime();
void drawPattern(const byte raw[8]);
void homeLegs();

// Smart Non-Blocking Delay
bool smartDelay(unsigned int ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    if (checkTouchPressed()) {
      if ((currentExperiment == 5 && !exp5PetDone) || (currentExperiment == 8 && !exp8PetDone)) {
        return true;
      }
      abortFlag = true;
      return true;
    }
    delay(5);
  }
  return false;
}

// ==================== MAX7219 ENGINE ====================
void writeRegister(byte reg, byte data) {
  digitalWrite(CS_PIN, LOW);
  delayMicroseconds(10);
  for (int i = 7; i >= 0; i--) {
    digitalWrite(CLK_PIN, LOW);
    digitalWrite(DIN_PIN, (reg & (1 << i)) ? HIGH : LOW);
    delayMicroseconds(10);
    digitalWrite(CLK_PIN, HIGH);
    delayMicroseconds(10);
  }
  for (int i = 7; i >= 0; i--) {
    digitalWrite(CLK_PIN, LOW);
    digitalWrite(DIN_PIN, (data & (1 << i)) ? HIGH : LOW);
    delayMicroseconds(10);
    digitalWrite(CLK_PIN, HIGH);
    delayMicroseconds(10);
  }
  digitalWrite(CLK_PIN, LOW);
  delayMicroseconds(10);
  digitalWrite(CS_PIN, HIGH);
  delayMicroseconds(10);
}

void immediateMatrixBlank() {
  pinMode(DIN_PIN, OUTPUT);
  pinMode(CS_PIN,  OUTPUT);
  pinMode(CLK_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);

  writeRegister(0x0C, 0x00); 
  writeRegister(0x0F, 0x00);
  writeRegister(0x09, 0x00);
  writeRegister(0x0B, 0x07);
  writeRegister(0x0A, 0x00); // Minimum brightness

  for (int r = 1; r <= 8; r++) writeRegister(r, 0x00);
  writeRegister(0x0C, 0x01);
}

void drawPattern(const byte raw[8]) {
  byte output[8] = {0};
  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      bool bitVal = (raw[r] >> (7 - c)) & 0x01;
      if (bitVal) {
        int newR = c, newC = 7 - r; // Mode 1 (Upright, pins at TOP)
        output[newR] |= (1 << (7 - newC));
      }
    }
  }
  for (int r = 0; r < 8; r++) writeRegister(r + 1, output[r]);
}

// Bitmaps & Digits
const byte NEUTRAL[8]  = {0x00, 0x66, 0x66, 0x00, 0x00, 0x3C, 0x00, 0x00};
const byte HAPPY[8]    = {0x00, 0x24, 0x66, 0x00, 0x42, 0x24, 0x18, 0x00};
const byte SAD[8]      = {0x00, 0x66, 0x24, 0x00, 0x18, 0x24, 0x42, 0x00};
const byte WINK[8]     = {0x00, 0x24, 0x60, 0x00, 0x42, 0x24, 0x18, 0x00};
const byte SURPRISE[8] = {0x00, 0x66, 0x66, 0x00, 0x18, 0x24, 0x18, 0x00};
const byte ANGRY[8]    = {0x00, 0x42, 0x24, 0x00, 0x3C, 0x42, 0x00, 0x00};
const byte HEART[8]    = {0x00, 0x66, 0xFF, 0xFF, 0x7E, 0x3C, 0x18, 0x00};

const byte DIGIT_PATTERNS[9][8] = {
  {0x00, 0x66, 0x66, 0x00, 0x00, 0x3C, 0x00, 0x00}, // 0
  {0x00, 0x18, 0x38, 0x18, 0x18, 0x18, 0x7E, 0x00}, // 1
  {0x00, 0x3C, 0x66, 0x0C, 0x18, 0x30, 0x7E, 0x00}, // 2
  {0x00, 0x3C, 0x66, 0x1C, 0x06, 0x66, 0x3C, 0x00}, // 3
  {0x00, 0x0C, 0x1C, 0x3C, 0x6C, 0x7E, 0x0C, 0x00}, // 4
  {0x00, 0x7E, 0x60, 0x7C, 0x06, 0x66, 0x3C, 0x00}, // 5
  {0x00, 0x3C, 0x60, 0x7C, 0x66, 0x66, 0x3C, 0x00}, // 6
  {0x00, 0x7E, 0x06, 0x0C, 0x18, 0x30, 0x30, 0x00}, // 7
  {0x00, 0x3C, 0x66, 0x3C, 0x66, 0x66, 0x3C, 0x00}  // 8
};

// ==================== AUDIO SOUND ENGINE ====================
void playTone(int frequency, int durationMs) {
  tone(BUZZER_PIN, frequency, durationMs);
  smartDelay(durationMs);
  noTone(BUZZER_PIN);
}

void playTouchBeep() {
  playTone(1500, 80);
}

void playHappyTune() {
  playTone(523, 100); playTone(659, 100); playTone(784, 150);
}

void playAlarmTune() {
  for (int i = 0; i < 3; i++) {
    playTone(2200, 80);
    if (abortFlag) return;
    smartDelay(40);
  }
}

void playNumberAnnounceChime() {
  tone(BUZZER_PIN, 1000, 80); delay(80); noTone(BUZZER_PIN);
  delay(40);
  tone(BUZZER_PIN, 1800, 120); delay(120); noTone(BUZZER_PIN);
}

// ==================== SERVO MOTION ENGINE ====================
bool moveServos(int targetYL, int targetYR, int targetRL, int targetRR, int durationMs) {
  if (abortFlag) return false;

  targetYL = constrain(targetYL, 60, 120); // Strict Hip Safety Limit
  targetYR = constrain(targetYR, 60, 120);
  targetRL = constrain(targetRL, 20, 160);
  targetRR = constrain(targetRR, 20, 160);

  int steps = durationMs / 10;
  if (steps <= 0) steps = 1;

  float stepYL = (targetYL - posYL) / (float)steps;
  float stepYR = (targetYR - posYR) / (float)steps;
  float stepRL = (targetRL - posRL) / (float)steps;
  float stepRR = (targetRR - posRR) / (float)steps;

  for (int i = 1; i <= steps; i++) {
    if (checkTouchPressed()) {
      if ((currentExperiment == 5 && !exp5PetDone) || (currentExperiment == 8 && !exp8PetDone)) {
        return false;
      }
      abortFlag = true;
      return false;
    }

    servoYL.write(posYL + stepYL * i);
    servoYR.write(posYR + stepYR * i);
    servoRL.write(posRL + stepRL * i);
    servoRR.write(posRR + stepRR * i);
    delay(10);
  }

  posYL = targetYL; posYR = targetYR; posRL = targetRL; posRR = targetRR;
  return true;
}

void homeLegs() {
  moveServos(90, 90, 90, 90, 200);
}

void walkForward(int steps) {
  for (int i = 0; i < steps; i++) {
    if (abortFlag) break;
    if (!moveServos(90, 90, 115, 115, 250)) break;
    if (!moveServos(65, 65, 115, 115, 250)) break;
    if (!moveServos(65, 65, 65, 65, 250)) break;
    if (!moveServos(115, 115, 65, 65, 250)) break;
  }
  homeLegs();
}

void walkBackward(int steps) {
  for (int i = 0; i < steps; i++) {
    if (abortFlag) break;
    if (!moveServos(90, 90, 115, 115, 250)) break;
    if (!moveServos(115, 115, 115, 115, 250)) break;
    if (!moveServos(115, 115, 65, 65, 250)) break;
    if (!moveServos(65, 65, 65, 65, 250)) break;
  }
  homeLegs();
}

void danceRoutine() {
  for (int i = 0; i < 2; i++) {
    if (abortFlag) break;
    if (!moveServos(90, 90, 115, 65, 250)) break;
    if (!moveServos(65, 65, 115, 65, 250)) break;
    if (!moveServos(65, 65, 65, 115, 250)) break;
    if (!moveServos(115, 115, 65, 115, 250)) break;
  }
  for (int i = 0; i < 2; i++) {
    if (abortFlag) break;
    if (!moveServos(90, 90, 110, 70, 200)) break;
    if (!moveServos(90, 90, 70, 110, 200)) break;
  }
  for (int i = 0; i < 2; i++) {
    if (abortFlag) break;
    if (!moveServos(90, 90, 115, 115, 200)) break;
    if (!moveServos(65, 90, 115, 115, 200)) break;
    if (!moveServos(115, 90, 115, 115, 200)) break;
  }
  homeLegs();
}

// ==================== ULTRASONIC SENSOR ====================
float getDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1.0;
  return (duration / 58.0);
}

// High Priority Debounced Touch Read
bool checkTouchPressed() {
  if (digitalRead(TOUCH_PIN) == HIGH) {
    delay(30); // Fast 30ms debounce
    if (digitalRead(TOUCH_PIN) == HIGH) {
      return true;
    }
  }
  return false;
}

// Trigger Next Experiment
void advanceNextExperiment() {
  abortFlag = false;
  exp5PetDone = false; // Reset Exp 5 tracker
  exp8PetDone = false; // Reset Exp 8 tracker
  currentExperiment++;
  if (currentExperiment > 8) currentExperiment = 1;

  Serial.print("\n=================================");
  Serial.print("  ADVANCING TO EXPERIMENT ");
  Serial.println(currentExperiment);
  Serial.println("=================================");

  playNumberAnnounceChime();
  homeLegs();

  // DISPLAY LARGE DIGIT NUMBER (1 to 8) FOR 2 SECONDS FIRST!
  drawPattern(DIGIT_PATTERNS[currentExperiment]);
  smartDelay(2000);

  writeRegister(0x00, 0x00);
  smartDelay(200);
}

// ==================== SETUP ====================
void setup() {
  immediateMatrixBlank();

  Serial.begin(9600);
  delay(1000);

  Serial.println("=================================================");
  Serial.println("  INXH ROBOTICS BOB GRAND DEMO MASTER SKETCH");
  Serial.println("=================================================");

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(TOUCH_PIN,  INPUT);
  pinMode(TILT_PIN,   INPUT_PULLUP);
  pinMode(TRIG_PIN,   OUTPUT);
  pinMode(ECHO_PIN,   INPUT);

  servoYL.attach(PIN_YL);
  servoYR.attach(PIN_YR);
  servoRL.attach(PIN_RL);
  servoRR.attach(PIN_RR);

  homeLegs();

  drawPattern(HAPPY);
  playHappyTune();
  smartDelay(1000);
  drawPattern(NEUTRAL);
  Serial.println("-> Ready! Touch switch anytime to start Experiment 1!");
}

// ==================== MAIN LOOP ====================
void loop() {
  // Navigation Touch Check
  if (abortFlag) {
    advanceNextExperiment();
  }

  // Handle Touch input for Navigation vs Exp 5 / Exp 8 Petting
  if (checkTouchPressed()) {
    if ((currentExperiment == 5 && !exp5PetDone) || (currentExperiment == 8 && !exp8PetDone)) {
      // Allow Exp 5 & Exp 8 to run their pet reaction first!
    } else {
      advanceNextExperiment();
    }
  }

  switch (currentExperiment) {
    case 0:
      drawPattern(NEUTRAL);
      smartDelay(100);
      break;

    case 1: // Exp 1: Basic Movement
      Serial.println("  [Exp 1] Running Forward & Backward Walk...");
      drawPattern(HAPPY);
      walkForward(2);
      if (!abortFlag) { smartDelay(500); walkBackward(2); }
      if (!abortFlag) { drawPattern(NEUTRAL); smartDelay(1000); }
      break;

    case 2: // Exp 2: Dance Routine
      Serial.println("  [Exp 2] Running Dance Routine...");
      drawPattern(HAPPY);
      danceRoutine();
      if (!abortFlag) { drawPattern(NEUTRAL); smartDelay(1000); }
      break;

    case 3: // Exp 3: Audio Tunes
      Serial.println("  [Exp 3] Running Audio Sound Effects...");
      drawPattern(HAPPY); playHappyTune(); if (!abortFlag) smartDelay(500);
      if (!abortFlag) { drawPattern(ANGRY); playAlarmTune(); }
      if (!abortFlag) { drawPattern(NEUTRAL); smartDelay(1000); }
      break;

    case 4: // Exp 4: Expressions & Spells
      Serial.println("  [Exp 4] Displaying Expressions...");
      drawPattern(HAPPY);    if (smartDelay(1000)) break;
      drawPattern(WINK);     if (smartDelay(1000)) break;
      drawPattern(SURPRISE); if (smartDelay(1000)) break;
      drawPattern(HEART);    if (smartDelay(1000)) break;
      drawPattern(NEUTRAL);  smartDelay(500);
      break;

    case 5: // Exp 5: Touch Pet Mode
      if (!exp5PetDone) {
        Serial.println("  [Exp 5] Waiting for Touch to demonstrate Pet Reaction...");
        drawPattern(NEUTRAL);
        if (checkTouchPressed()) {
          Serial.println("  [Exp 5] TOUCH DETECTED! Running Petting Routine...");
          drawPattern(HEART);
          playHappyTune();
          danceRoutine();
          exp5PetDone = true; // Pet routine completed! Next touch will advance to Exp 6.
          drawPattern(HAPPY);
          Serial.println("  [Exp 5] Pet Routine Done! Touch again to advance to Exp 6.");
          smartDelay(500);
        } else {
          smartDelay(100);
        }
      } else {
        drawPattern(HAPPY);
        smartDelay(100);
      }
      break;

    case 6: // Exp 6: Tilt Alarm Protection
      if (digitalRead(TILT_PIN) == HIGH) {
        drawPattern(ANGRY); playAlarmTune();
      } else {
        drawPattern(HAPPY);
        smartDelay(150);
      }
      break;

    case 7: // Exp 7: Obstacle Avoidance
      {
        float d = getDistanceCM();
        if (d > 0 && d < 18.0) {
          drawPattern(SURPRISE); playTone(1600, 80); walkBackward(1);
        } else {
          drawPattern(HAPPY); walkForward(1);
        }
      }
      smartDelay(200);
      break;

    case 8: // Exp 8: PUPPY BOB Ultimate AI (Hand Follow + Petting + Fall Alarm)
      if (digitalRead(TILT_PIN) == HIGH) { // Priority 1: Fall Protection
        drawPattern(ANGRY); 
        playAlarmTune();
      } 
      else if (!exp8PetDone && checkTouchPressed()) { // Priority 2: Petting Demonstration
        Serial.println("  [Exp 8] TOUCH DETECTED! Running Petting Routine...");
        drawPattern(HEART);
        playHappyTune();
        danceRoutine();
        exp8PetDone = true; // Pet routine completed! Next touch will advance to Exp 1.
        drawPattern(HAPPY);
        Serial.println("  [Exp 8] Pet Routine Done! Touch again to advance to Exp 1.");
        smartDelay(500);
      } 
      else { // Priority 3: Distance Tracking / Hand Following
        float d = getDistanceCM();
        if (d > 8.0 && d < 22.0) {
          drawPattern(HAPPY); walkForward(1);
        } else if (d <= 8.0 && d > 0) {
          drawPattern(SURPRISE); walkBackward(1);
        } else {
          drawPattern(NEUTRAL);
        }
        smartDelay(150);
      }
      break;
  }
}
