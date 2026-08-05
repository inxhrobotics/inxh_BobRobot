/*
  MAX7219 LED Matrix Complete Educational Test Sketch (180° Rotation Fix)
  
  Pin Assignments:
  - DIN -> Arduino Digital Pin 11
  - CS  -> Arduino Digital Pin 12
  - CLK -> Arduino Digital Pin 13
  
  Orientation Fix:
  - Mode 2: 180° Rotation (Adds another 90° rotation)
*/

#include <Arduino.h>

const int DIN_PIN = 11;
const int CS_PIN  = 12;
const int CLK_PIN = 13;

// Set Transformation Mode to 2 (180° Rotation)
const int MATRIX_TRANSFORM_MODE = 2;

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
  pinMode(DIN_PIN, OUTPUT);
  pinMode(CS_PIN,  OUTPUT);
  pinMode(CLK_PIN, OUTPUT);

  digitalWrite(CS_PIN, HIGH);
  digitalWrite(CLK_PIN, LOW);
  digitalWrite(DIN_PIN, LOW);
  delay(100);

  writeRegister(0x0F, 0x00);
  writeRegister(0x09, 0x00);
  writeRegister(0x0B, 0x07);
  writeRegister(0x0A, 0x02);
  writeRegister(0x0C, 0x01);

  for (int r = 1; r <= 8; r++) {
    writeRegister(r, 0x00);
  }
}

void clearMatrix() {
  for (int r = 1; r <= 8; r++) {
    writeRegister(r, 0x00);
  }
}

// Transformed Bitmap Renderer
void drawPattern(const byte raw[8]) {
  byte output[8] = {0};

  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      bool bitVal = (raw[r] >> (7 - c)) & 0x01;
      if (bitVal) {
        int newR = r, newC = c;
        switch (MATRIX_TRANSFORM_MODE) {
          case 0: newR = r; newC = c; break;
          case 1: newR = c; newC = 7 - r; break;
          case 2: newR = 7 - r; newC = 7 - c; break; // 180° Rotation
          case 3: newR = 7 - c; newC = r; break;
          case 4: newR = r; newC = 7 - c; break;
          case 5: newR = 7 - r; newC = c; break;
          case 6: newR = c; newC = r; break;
          case 7: newR = 7 - c; newC = 7 - r; break;
        }
        output[newR] |= (1 << (7 - newC));
      }
    }
  }

  for (int r = 0; r < 8; r++) {
    writeRegister(r + 1, output[r]);
  }
}

// Bitmaps
const byte NEUTRAL[8]  = {0x00, 0x66, 0x66, 0x00, 0x00, 0x3C, 0x00, 0x00};
const byte HAPPY[8]    = {0x00, 0x24, 0x66, 0x00, 0x42, 0x24, 0x18, 0x00};
const byte SAD[8]      = {0x00, 0x66, 0x24, 0x00, 0x18, 0x24, 0x42, 0x00};
const byte WINK[8]     = {0x00, 0x24, 0x60, 0x00, 0x42, 0x24, 0x18, 0x00};
const byte SURPRISE[8] = {0x00, 0x66, 0x66, 0x00, 0x18, 0x24, 0x18, 0x00};
const byte ANGRY[8]    = {0x00, 0x42, 0x24, 0x00, 0x3C, 0x42, 0x00, 0x00};
const byte HEART[8]    = {0x00, 0x66, 0xFF, 0xFF, 0x7E, 0x3C, 0x18, 0x00};
const byte SLEEP[8]    = {0x00, 0x7E, 0x0C, 0x18, 0x30, 0x7E, 0x00, 0x00};
const byte LOOK_L[8]   = {0x00, 0x33, 0x33, 0x00, 0x00, 0x1E, 0x00, 0x00};
const byte LOOK_R[8]   = {0x00, 0xCC, 0xCC, 0x00, 0x00, 0x78, 0x00, 0x00};

const byte ARROW_UP[8]   = {0x18, 0x3C, 0x7E, 0x18, 0x18, 0x18, 0x18, 0x00};
const byte BORDER_BOX[8] = {0xFF, 0x81, 0x81, 0x81, 0x81, 0x81, 0x81, 0xFF};
const byte CROSS[8]      = {0x81, 0x42, 0x24, 0x18, 0x18, 0x24, 0x42, 0x81};
const byte CHECKER[8]    = {0xAA, 0x55, 0xAA, 0x55, 0xAA, 0x55, 0xAA, 0x55};

const byte CHAR_B[8] = {0x00, 0x7C, 0x46, 0x7C, 0x46, 0x7C, 0x00, 0x00};
const byte CHAR_O[8] = {0x00, 0x38, 0x44, 0x44, 0x44, 0x38, 0x00, 0x00};
const byte CHAR_H[8] = {0x00, 0x44, 0x44, 0x7C, 0x44, 0x44, 0x00, 0x00};
const byte CHAR_I[8] = {0x00, 0x38, 0x10, 0x10, 0x10, 0x38, 0x00, 0x00};
const byte CHAR_EXCLAMATION[8] = {0x00, 0x10, 0x10, 0x10, 0x00, 0x10, 0x00, 0x00};

void setup() {
  Serial.begin(9600);
  delay(1500);
  Serial.println("Starting Bob LED Matrix 180° Rotated Demo...");

  initMatrix();
}

void loop() {
  Serial.println("\n[Section 1] Displaying Expressions (180°)...");
  drawPattern(NEUTRAL); delay(2000);
  drawPattern(HAPPY); delay(2000);
  drawPattern(WINK); delay(2000);
  drawPattern(SURPRISE); delay(2000);
  drawPattern(HEART); delay(2000);
  drawPattern(SAD); delay(2000);
  drawPattern(ANGRY); delay(2000);
  drawPattern(SLEEP); delay(2000);
  drawPattern(LOOK_L); delay(1200);
  drawPattern(LOOK_R); delay(1200);

  Serial.println("\n[Section 2] Displaying Shapes...");
  drawPattern(ARROW_UP); delay(1500);
  drawPattern(BORDER_BOX); delay(1500);
  drawPattern(CROSS); delay(1500);
  drawPattern(CHECKER); delay(1500);

  Serial.println("\n[Section 3] Displaying Text 'B-O-B' and 'H-I-!'...");
  drawPattern(CHAR_B); delay(1000);
  drawPattern(CHAR_O); delay(1000);
  drawPattern(CHAR_B); delay(1500);
  clearMatrix(); delay(500);

  drawPattern(CHAR_H); delay(1000);
  drawPattern(CHAR_I); delay(1000);
  drawPattern(CHAR_EXCLAMATION); delay(1500);
  clearMatrix(); delay(1000);
}
