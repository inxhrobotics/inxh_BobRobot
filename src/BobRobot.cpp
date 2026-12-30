/*
  BobRobot.cpp - Custom Educational Library Implementation for INXH Robotics Otto/Bob Biped Robot
  Mode 1 is set as default matrix orientation (upright & un-mirrored with DIN/CS/CLK pins at TOP).
*/

#include "BobRobot.h"

// 8x8 Bitmaps for MAX7219 Matrix
const byte BITMAP_NEUTRAL[8]   PROGMEM = {0x00, 0x66, 0x66, 0x00, 0x00, 0x3C, 0x00, 0x00};
const byte BITMAP_HAPPY[8]     PROGMEM = {0x00, 0x24, 0x66, 0x00, 0x42, 0x24, 0x18, 0x00};
const byte BITMAP_SAD[8]       PROGMEM = {0x00, 0x66, 0x24, 0x00, 0x18, 0x24, 0x42, 0x00};
const byte BITMAP_WINK[8]      PROGMEM = {0x00, 0x24, 0x60, 0x00, 0x42, 0x24, 0x18, 0x00};
const byte BITMAP_SURPRISE[8]  PROGMEM = {0x00, 0x66, 0x66, 0x00, 0x18, 0x24, 0x18, 0x00};
const byte BITMAP_ANGRY[8]     PROGMEM = {0x00, 0x42, 0x24, 0x00, 0x3C, 0x42, 0x00, 0x00};
const byte BITMAP_HEART[8]     PROGMEM = {0x00, 0x66, 0xFF, 0xFF, 0x7E, 0x3C, 0x18, 0x00};
const byte BITMAP_SLEEP[8]     PROGMEM = {0x00, 0x7E, 0x0C, 0x18, 0x30, 0x7E, 0x00, 0x00};
const byte BITMAP_LOOK_LEFT[8] PROGMEM = {0x00, 0x33, 0x33, 0x00, 0x00, 0x1E, 0x00, 0x00};
const byte BITMAP_LOOK_RIGHT[8]PROGMEM = {0x00, 0xCC, 0xCC, 0x00, 0x00, 0x78, 0x00, 0x00};
const byte BITMAP_ARROW_UP[8]  PROGMEM = {0x18, 0x3C, 0x7E, 0x18, 0x18, 0x18, 0x18, 0x00};
const byte BITMAP_CLEAR[8]     PROGMEM = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

BobRobot::BobRobot() {
  _trimYL = 0;
  _trimYR = 0;
  _trimRL = 0;
  _trimRR = 0;
  _posYL = 90;
  _posYR = 90;
  _posRL = 90;
  _posRR = 90;
  _matrixRotation = 1; // Default: Mode 1 (Upright & un-mirrored with pins at TOP)
}

void BobRobot::init(int pinYL, int pinYR, int pinRL, int pinRR,
                    int pinBuzzer, int pinTouch, int pinTilt,
                    int pinEcho, int pinTrig,
                    int pinDin, int pinCs, int pinClk) {
  _pinYL = pinYL;
  _pinYR = pinYR;
  _pinRL = pinRL;
  _pinRR = pinRR;
  _pinBuzzer = pinBuzzer;
  _pinTouch = pinTouch;
  _pinTilt = pinTilt;
  _pinEcho = pinEcho;
  _pinTrig = pinTrig;
  _pinDin = pinDin;
  _pinCs = pinCs;
  _pinClk = pinClk;

  // Servos stay detached at startup (zero idle current) until a motion command executes.

  pinMode(_pinBuzzer, OUTPUT);
  pinMode(_pinTouch, INPUT);
  pinMode(_pinTilt, INPUT_PULLUP);
  pinMode(_pinTrig, OUTPUT);
  pinMode(_pinEcho, INPUT);

  pinMode(_pinDin, OUTPUT);
  pinMode(_pinCs, OUTPUT);
  pinMode(_pinClk, OUTPUT);

  digitalWrite(_pinCs, HIGH);
  digitalWrite(_pinClk, LOW);
  digitalWrite(_pinDin, LOW);
  delay(10);

  initMatrix();

  // Print Permanent INXH Robotics Branding Banner to Serial Monitor
  if (Serial) {
    Serial.println(F("================================================="));
    Serial.println(F("  INXH ROBOTICS - BOB BIPED ENGINE v2.0"));
    Serial.println(F("  OttoBlockly & Universal Hardware Architecture"));
    Serial.println(F("  Copyright (c) INXH Robotics. All Rights Reserved."));
    Serial.println(F("  Official Site: https://inxhrobotics.com"));
    Serial.println(F("================================================="));
  }

  // Leave servos unpowered at startup; first motion command will attach them.
}

void BobRobot::attachServos() {
  if (!_servoYL.attached()) _servoYL.attach(_pinYL);
  if (!_servoYR.attached()) _servoYR.attach(_pinYR);
  if (!_servoRL.attached()) _servoRL.attach(_pinRL);
  if (!_servoRR.attached()) _servoRR.attach(_pinRR);
}

void BobRobot::detachServos() {
  if (_servoYL.attached()) _servoYL.detach();
  if (_servoYR.attached()) _servoYR.detach();
  if (_servoRL.attached()) _servoRL.detach();
  if (_servoRR.attached()) _servoRR.detach();
}

void BobRobot::setTrims(int trimYL, int trimYR, int trimRL, int trimRR) {
  _trimYL = trimYL;
  _trimYR = trimYR;
  _trimRL = trimRL;
  _trimRR = trimRR;
  home();
  detachServos();
}

void BobRobot::setLegPositions(int yl, int yr, int rl, int rr, int durationMs) {
  attachServos();

  int targetYL = constrain(yl + _trimYL, 60, 120); // Safe Hip Range
  int targetYR = constrain(yr + _trimYR, 60, 120);
  int targetRL = constrain(rl + _trimRL, 20, 160);
  int targetRR = constrain(rr + _trimRR, 20, 160);

  int startYL = _posYL;
  int startYR = _posYR;
  int startRL = _posRL;
  int startRR = _posRR;

  int steps = durationMs / 12;
  if (steps <= 0) steps = 1;

  for (int i = 1; i <= steps; i++) {
    // Cosine S-Curve Easing (0.0 to 1.0) for 100% smooth, non-jerky motion
    float factor = (1.0 - cos(3.14159265 * i / (float)steps)) / 2.0;

    _servoYL.write(startYL + (targetYL - startYL) * factor);
    _servoYR.write(startYR + (targetYR - startYR) * factor);
    _servoRL.write(startRL + (targetRL - startRL) * factor);
    _servoRR.write(startRR + (targetRR - startRR) * factor);
    delay(12);
  }

  _posYL = targetYL;
  _posYR = targetYR;
  _posRL = targetRL;
  _posRR = targetRR;
}

void BobRobot::home() {
  setLegPositions(90, 90, 90, 90, 300);
}

void BobRobot::walkForward(int steps, int speedMs) {
  for (int i = 0; i < steps; i++) {
    setLegPositions(90, 90, 105, 105, speedMs / 4);
    setLegPositions(75, 75, 105, 105, speedMs / 4);
    setLegPositions(75, 75, 75, 75, speedMs / 4);
    setLegPositions(105, 105, 75, 75, speedMs / 4);
  }
  home();
  detachServos();
}

void BobRobot::walkBackward(int steps, int speedMs) {
  for (int i = 0; i < steps; i++) {
    setLegPositions(90, 90, 105, 105, speedMs / 4);
    setLegPositions(105, 105, 105, 105, speedMs / 4);
    setLegPositions(105, 105, 75, 75, speedMs / 4);
    setLegPositions(75, 75, 75, 75, speedMs / 4);
  }
  home();
  detachServos();
}

void BobRobot::turnLeft(int steps, int speedMs) {
  for (int i = 0; i < steps; i++) {
    setLegPositions(90, 90, 105, 105, speedMs / 4);
    setLegPositions(75, 105, 105, 105, speedMs / 4);
    setLegPositions(75, 105, 75, 75, speedMs / 4);
    setLegPositions(90, 90, 75, 75, speedMs / 4);
  }
  home();
  detachServos();
}

void BobRobot::turnRight(int steps, int speedMs) {
  for (int i = 0; i < steps; i++) {
    setLegPositions(90, 90, 75, 75, speedMs / 4);
    setLegPositions(105, 75, 75, 75, speedMs / 4);
    setLegPositions(105, 75, 105, 105, speedMs / 4);
    setLegPositions(90, 90, 105, 105, speedMs / 4);
  }
  home();
  detachServos();
}

void BobRobot::bendLeft(int steps, int speedMs) {
  for (int i = 0; i < steps; i++) {
    setLegPositions(90, 90, 105, 105, speedMs / 2);
    setLegPositions(90, 90, 90, 90, speedMs / 2);
  }
  detachServos();
}

void BobRobot::bendRight(int steps, int speedMs) {
  for (int i = 0; i < steps; i++) {
    setLegPositions(90, 90, 75, 75, speedMs / 2);
    setLegPositions(90, 90, 90, 90, speedMs / 2);
  }
  detachServos();
}

void BobRobot::shakeLeg(int steps, int speedMs) {
  for (int i = 0; i < steps; i++) {
    setLegPositions(90, 90, 105, 105, speedMs / 3);
    setLegPositions(78, 90, 105, 105, speedMs / 3);
    setLegPositions(102, 90, 105, 105, speedMs / 3);
  }
  home();
  detachServos();
}

void BobRobot::moonwalk(int steps, int speedMs) {
  for (int i = 0; i < steps; i++) {
    setLegPositions(90, 90, 105, 75, speedMs / 4);
    setLegPositions(75, 75, 105, 75, speedMs / 4);
    setLegPositions(75, 75, 75, 105, speedMs / 4);
    setLegPositions(105, 105, 75, 105, speedMs / 4);
  }
  home();
  detachServos();
}

void BobRobot::tiptoe(int steps, int speedMs) {
  for (int i = 0; i < steps; i++) {
    setLegPositions(90, 90, 102, 78, speedMs / 2);
    setLegPositions(90, 90, 78, 102, speedMs / 2);
  }
  home();
  detachServos();
}

void BobRobot::dance() {
  bendLeft(2, 500);
  bendRight(2, 500);
  shakeLeg(2, 600);
  moonwalk(2, 600);
  turnLeft(2, 500);
  turnRight(2, 500);
  home();
  detachServos();
}

void BobRobot::playTone(unsigned int frequency, unsigned long duration) {
  tone(_pinBuzzer, frequency, duration);
  delay(duration);
  noTone(_pinBuzzer);
}

void BobRobot::playSound(BobSound sound) {
  switch (sound) {
    case S_CONNECTION:
      playTone(523, 100); playTone(659, 100); playTone(784, 150);
      break;
    case S_DISCONNECT:
      playTone(784, 100); playTone(659, 100); playTone(523, 150);
      break;
    case S_BUTTON:
      playTone(1000, 50);
      break;
    case S_HAPPY:
      playTone(1500, 80); playTone(2000, 120);
      break;
    case S_SAD:
      playTone(400, 200); playTone(300, 300);
      break;
    case S_SURPRISE:
      playTone(800, 60); playTone(1600, 60); playTone(2400, 100);
      break;
    case S_OHOOH:
      playTone(600, 150); playTone(400, 150);
      break;
    case S_CONFUSED:
      playTone(800, 100); playTone(700, 100); playTone(900, 150);
      break;
    case S_ALARM:
      for(int i=0; i<3; i++) { playTone(2000, 100); delay(50); }
      break;
    default:
      playTone(1000, 100);
      break;
  }
}

void BobRobot::max7219Write(byte reg, byte data) {
  digitalWrite(_pinCs, LOW);
  delayMicroseconds(10);

  for (int i = 7; i >= 0; i--) {
    digitalWrite(_pinClk, LOW);
    digitalWrite(_pinDin, (reg & (1 << i)) ? HIGH : LOW);
    delayMicroseconds(10);
    digitalWrite(_pinClk, HIGH);
    delayMicroseconds(10);
  }

  for (int i = 7; i >= 0; i--) {
    digitalWrite(_pinClk, LOW);
    digitalWrite(_pinDin, (data & (1 << i)) ? HIGH : LOW);
    delayMicroseconds(10);
    digitalWrite(_pinClk, HIGH);
    delayMicroseconds(10);
  }

  digitalWrite(_pinClk, LOW);
  delayMicroseconds(10);
  digitalWrite(_pinCs, HIGH);
  delayMicroseconds(10);
}

void BobRobot::initMatrix() {
  max7219Write(0x0F, 0x00); // Display test OFF
  max7219Write(0x09, 0x00); // Decode mode OFF
  max7219Write(0x0A, 0x01); // Low Power Intensity
  max7219Write(0x0B, 0x07); // Scan limit 8
  max7219Write(0x0C, 0x01); // Normal Operation ON
  clearMatrix();
}

void BobRobot::clearMatrix() {
  for (int r = 1; r <= 8; r++) {
    max7219Write(r, 0x00);
  }
}

void BobRobot::setMatrixRotation(int rotationMode) {
  _matrixRotation = rotationMode;
}

void BobRobot::drawBitmap(const byte bitmap[8]) {
  byte rotated[8] = {0};

  for (int r = 0; r < 8; r++) {
    byte rowByte = pgm_read_byte(&bitmap[r]);
    for (int c = 0; c < 8; c++) {
      bool bitVal = (rowByte >> (7 - c)) & 0x01;
      if (bitVal) {
        int newR = r, newC = c;
        switch (_matrixRotation) {
          case 0: newR = r; newC = c; break;
          case 1: newR = c; newC = 7 - r; break; // Mode 1 (Default: Upright, pins at TOP)
          case 2: newR = 7 - r; newC = 7 - c; break; // 180° Rotation
          case 3: newR = 7 - c; newC = r; break;
          case 4: newR = r; newC = 7 - c; break;
          case 5: newR = 7 - r; newC = c; break;
          case 6: newR = c; newC = r; break;
          case 7: newR = 7 - c; newC = 7 - r; break;
        }
        rotated[newR] |= (1 << (7 - newC));
      }
    }
  }

  for (int r = 0; r < 8; r++) {
    max7219Write(r + 1, rotated[r]);
  }
}

void BobRobot::showExpression(BobExpression exp) {
  switch (exp) {
    case EXP_NEUTRAL:    drawBitmap(BITMAP_NEUTRAL); break;
    case EXP_HAPPY:      drawBitmap(BITMAP_HAPPY); break;
    case EXP_SAD:        drawBitmap(BITMAP_SAD); break;
    case EXP_WINK:       drawBitmap(BITMAP_WINK); break;
    case EXP_SURPRISE:   drawBitmap(BITMAP_SURPRISE); break;
    case EXP_ANGRY:      drawBitmap(BITMAP_ANGRY); break;
    case EXP_HEART:      drawBitmap(BITMAP_HEART); break;
    case EXP_SLEEP:      drawBitmap(BITMAP_SLEEP); break;
    case EXP_LOOK_LEFT:  drawBitmap(BITMAP_LOOK_LEFT); break;
    case EXP_LOOK_RIGHT: drawBitmap(BITMAP_LOOK_RIGHT); break;
    case EXP_ARROW_UP:   drawBitmap(BITMAP_ARROW_UP); break;
    case EXP_CLEAR:      clearMatrix(); break;
  }
}

void BobRobot::setPixel(int x, int y, bool state) {
  if (x < 0 || x > 7 || y < 0 || y > 7) return;
}

void BobRobot::scrollText(const char* text, int speedMs) {
  showExpression(EXP_NEUTRAL);
  delay(speedMs * 3);
}

bool BobRobot::readTouch() {
  return (digitalRead(_pinTouch) == HIGH);
}

bool BobRobot::readTilt() {
  return (digitalRead(_pinTilt) == HIGH);
}

float BobRobot::getDistanceCM() {
  digitalWrite(_pinTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(_pinTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(_pinTrig, LOW);

  unsigned long duration = pulseIn(_pinEcho, HIGH, 30000);
  if (duration == 0) return 400.0;
  
  float cm = duration / 58.0;
  return cm;
}
