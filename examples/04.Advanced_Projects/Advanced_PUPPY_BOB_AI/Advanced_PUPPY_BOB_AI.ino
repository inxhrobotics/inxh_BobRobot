/*
  ================================================================================
  INXH Robotics Bob Kit - ADVANCED PROJECT 1: PUPPY BOB AI COMPANION
  ================================================================================
  Educational Focus:
  - Multi-State Finite State Machine (FSM) architecture.
  - 6 Autonomous Personality States:
      1. STATE_SLEEP        : Automatic Zzz after 15 seconds of inactivity.
      2. STATE_IDLE         : Gentle neutral breathing expression.
      3. STATE_PET_HAPPY    : Wakes up, displays Heart eyes, plays tune & dances!
      4. STATE_FOLLOW_HAND  : Sonar detects hand (12-25cm) & walks forward to follow!
      5. STATE_OBSTACLE_EVADE: Sonar detects wall (<12cm), beeps & backs away!
      6. STATE_FALLEN_ALARM : Tilt sensor detects tumble, triggers warning siren!
  ================================================================================
*/

#include <Arduino.h>
#include <Servo.h>

const int PIN_YL     = 2;
const int PIN_YR     = 3;
const int PIN_RL     = 4;
const int PIN_RR     = 5;
const int BUZZER_PIN = 13;
const int TOUCH_PIN  = A0;
const int TILT_PIN   = 10;
const int ECHO_PIN   = 9;
const int TRIG_PIN   = 8;
const int DIN_PIN    = A3;
const int CS_PIN     = A2;
const int CLK_PIN    = A1;

Servo servoYL, servoYR, servoRL, servoRR;
int posYL = 90, posYR = 90, posRL = 90, posRR = 90;

enum RobotState {
  STATE_SLEEP,
  STATE_IDLE,
  STATE_PET_HAPPY,
  STATE_FOLLOW_HAND,
  STATE_OBSTACLE_EVADE,
  STATE_FALLEN_ALARM
};

RobotState currentState = STATE_IDLE;
unsigned long lastStateChange = 0;

void moveServos(int yl, int yr, int rl, int rr, int durationMs) {
  yl = constrain(yl, 60, 120); // Safety limit for hips
  yr = constrain(yr, 60, 120);
  rl = constrain(rl, 20, 160);
  rr = constrain(rr, 20, 160);

  int steps = durationMs / 10;
  if (steps <= 0) steps = 1;

  float sYL = (yl - posYL) / (float)steps;
  float sYR = (yr - posYR) / (float)steps;
  float sRL = (rl - posRL) / (float)steps;
  float sRR = (rr - posRR) / (float)steps;

  for (int i = 1; i <= steps; i++) {
    servoYL.write(posYL + sYL * i);
    servoYR.write(posYR + sYR * i);
    servoRL.write(posRL + sRL * i);
    servoRR.write(posRR + sRR * i);
    delay(10);
  }

  posYL = yl; posYR = yr; posRL = rl; posRR = rr;
}

void homeLegs() { moveServos(90, 90, 90, 90, 200); }

void walkForward(int steps) {
  for (int i = 0; i < steps; i++) {
    moveServos(90, 90, 115, 115, 250);
    moveServos(65, 65, 115, 115, 250);
    moveServos(65, 65, 65, 65, 250);
    moveServos(115, 115, 65, 65, 250);
  }
  homeLegs();
}

void walkBackward(int steps) {
  for (int i = 0; i < steps; i++) {
    moveServos(90, 90, 115, 115, 250);
    moveServos(115, 115, 115, 115, 250);
    moveServos(115, 115, 65, 65, 250);
    moveServos(65, 65, 65, 65, 250);
  }
  homeLegs();
}

void happyDance() {
  for (int i = 0; i < 2; i++) {
    moveServos(90, 90, 110, 70, 150);
    moveServos(90, 90, 70, 110, 150);
  }
  homeLegs();
}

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

void initMatrix() {
  pinMode(DIN_PIN, OUTPUT); pinMode(CS_PIN, OUTPUT); pinMode(CLK_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);
  writeRegister(0x0F, 0x00); writeRegister(0x09, 0x00);
  writeRegister(0x0B, 0x07); writeRegister(0x0A, 0x00);
  writeRegister(0x0C, 0x01);
  for (int r = 1; r <= 8; r++) writeRegister(r, 0x00);
}

void drawPattern(const byte raw[8]) {
  byte output[8] = {0};
  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      if ((raw[r] >> (7 - c)) & 0x01) {
        int newR = c, newC = 7 - r; // Mode 1 (Upright, pins at TOP)
        output[newR] |= (1 << (7 - newC));
      }
    }
  }
  for (int r = 0; r < 8; r++) writeRegister(r + 1, output[r]);
}

const byte BITMAP_NEUTRAL[8]  = {0x00, 0x66, 0x66, 0x00, 0x00, 0x3C, 0x00, 0x00};
const byte BITMAP_HAPPY[8]    = {0x00, 0x24, 0x66, 0x00, 0x42, 0x24, 0x18, 0x00};
const byte BITMAP_HEART[8]    = {0x00, 0x66, 0xFF, 0xFF, 0x7E, 0x3C, 0x18, 0x00};
const byte BITMAP_SURPRISE[8] = {0x00, 0x66, 0x66, 0x00, 0x18, 0x24, 0x18, 0x00};
const byte BITMAP_ANGRY[8]    = {0x00, 0x42, 0x24, 0x00, 0x3C, 0x42, 0x00, 0x00};
const byte BITMAP_SLEEP[8]    = {0x00, 0x7E, 0x0C, 0x18, 0x30, 0x7E, 0x00, 0x00};

void playTone(int freq, int durationMs) {
  tone(BUZZER_PIN, freq, durationMs);
  delay(durationMs);
  noTone(BUZZER_PIN);
}

float getDistanceCM() {
  digitalWrite(TRIG_PIN, LOW); delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1.0;
  return (duration / 58.0);
}

void setup() {
  Serial.begin(9600);
  delay(1000);
  pinMode(BUZZER_PIN, OUTPUT); pinMode(TOUCH_PIN, INPUT);
  pinMode(TILT_PIN, INPUT_PULLUP); pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  servoYL.attach(PIN_YL); servoYR.attach(PIN_YR);
  servoRL.attach(PIN_RL); servoRR.attach(PIN_RR);

  initMatrix();
  homeLegs();
  drawPattern(BITMAP_HAPPY);
  playTone(523, 100); playTone(659, 100); playTone(784, 150);
  delay(500);
  drawPattern(BITMAP_NEUTRAL);
  lastStateChange = millis();
}

void loop() {
  bool isTouched = (digitalRead(TOUCH_PIN) == HIGH);
  bool isTilted  = (digitalRead(TILT_PIN) == HIGH);
  float dist     = getDistanceCM();

  if (isTilted) {
    currentState = STATE_FALLEN_ALARM;
  }
  else if (isTouched) {
    currentState = STATE_PET_HAPPY;
    lastStateChange = millis();
  }
  else if (dist > 0 && dist < 12.0) {
    currentState = STATE_OBSTACLE_EVADE;
    lastStateChange = millis();
  }
  else if (dist >= 12.0 && dist <= 25.0) {
    currentState = STATE_FOLLOW_HAND;
    lastStateChange = millis();
  }
  else if (millis() - lastStateChange > 15000 && currentState != STATE_SLEEP) {
    currentState = STATE_SLEEP;
  }

  switch (currentState) {
    case STATE_FALLEN_ALARM:
      Serial.println("[AI FSM] State: FALLEN ALARM!");
      drawPattern(BITMAP_ANGRY);
      playTone(2200, 100); delay(50);
      playTone(1500, 100);
      break;

    case STATE_PET_HAPPY:
      Serial.println("[AI FSM] State: PET HAPPY!");
      drawPattern(BITMAP_HEART);
      playTone(1500, 80); playTone(2000, 120);
      happyDance();
      drawPattern(BITMAP_NEUTRAL);
      currentState = STATE_IDLE;
      break;

    case STATE_FOLLOW_HAND:
      Serial.println("[AI FSM] State: FOLLOWING HAND!");
      drawPattern(BITMAP_HAPPY);
      walkForward(1);
      break;

    case STATE_OBSTACLE_EVADE:
      Serial.println("[AI FSM] State: OBSTACLE EVADE!");
      drawPattern(BITMAP_SURPRISE);
      playTone(1800, 80);
      walkBackward(1);
      break;

    case STATE_SLEEP:
      Serial.println("[AI FSM] State: SLEEP MODE (Zzz...)");
      drawPattern(BITMAP_SLEEP);
      delay(500);
      break;

    case STATE_IDLE:
    default:
      drawPattern(BITMAP_NEUTRAL);
      delay(200);
      break;
  }
}
