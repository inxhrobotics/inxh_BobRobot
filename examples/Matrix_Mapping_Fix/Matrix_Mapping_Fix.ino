/*
  MAX7219 Complete Matrix Transformation & Symmetry Test (FC-16 Fix)
  
  Solves:
  Distorted / Mirrored / Incorrect Facial Bitmaps on MAX7219 Modules.
  
  Tests all 8 geometric transformations:
  - Mode 0: Raw (Direct)
  - Mode 1: 90° CW Rotation
  - Mode 2: 180° Rotation
  - Mode 3: 270° CW Rotation
  - Mode 4: Horizontal Flip (Mirror Left-Right)
  - Mode 5: Vertical Flip (Mirror Up-Down)
  - Mode 6: FC-16 Standard (Rotate 90° CW + Horizontal Flip)
  - Mode 7: FC-16 Alternate (Rotate 90° CCW + Horizontal Flip)
*/

#include <Arduino.h>

const int DIN_PIN = 11;
const int CS_PIN  = 12;
const int CLK_PIN = 13;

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

// Clear Matrix
void clearMatrix() {
  for (int r = 1; r <= 8; r++) {
    writeRegister(r, 0x00);
  }
}

// Perfectly defined 8x8 Heart Bitmap
const byte HEART_MASTER[8] = {
  0b00000000,
  0b01100110,
  0b11111111,
  0b11111111,
  0b01111110,
  0b00111100,
  0b00011000,
  0b00000000
};

// Perfectly defined 8x8 Smile Bitmap
const byte SMILE_MASTER[8] = {
  0b00000000,
  0b01100110,
  0b01100110,
  0b00000000,
  0b10000001,
  0b01000010,
  0b00111100,
  0b00000000
};

// Transform 8x8 Bitmap across 8 geometric symmetry modes
void drawTransformed(const byte raw[8], int mode) {
  byte output[8] = {0};

  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      bool bitVal = (raw[r] >> (7 - c)) & 0x01;
      if (bitVal) {
        int newR = r, newC = c;
        switch (mode) {
          case 0: newR = r; newC = c; break;                       // Raw
          case 1: newR = c; newC = 7 - r; break;                   // 90° CW
          case 2: newR = 7 - r; newC = 7 - c; break;               // 180°
          case 3: newR = 7 - c; newC = r; break;                   // 270° CW
          case 4: newR = r; newC = 7 - c; break;                   // Horizontal Flip
          case 5: newR = 7 - r; newC = c; break;                   // Vertical Flip
          case 6: newR = c; newC = r; break;                       // FC-16 Standard (Transpose)
          case 7: newR = 7 - c; newC = 7 - r; break;               // FC-16 Anti-Transpose
        }
        output[newR] |= (1 << (7 - newC));
      }
    }
  }

  for (int r = 0; r < 8; r++) {
    writeRegister(r + 1, output[r]);
  }
}

void setup() {
  Serial.begin(9600);
  delay(1500);
  Serial.println("\n=================================================");
  Serial.println("  MAX7219 MATRIX TRANSFORM SCANNER (8 MODES)");
  Serial.println("  Watch Bob's face matrix!");
  Serial.println("  Note which MODE # gives a PERFECT Heart & Smile!");
  Serial.println("=================================================");

  initMatrix();
}

void loop() {
  for (int mode = 0; mode < 8; mode++) {
    Serial.print("\n>>> Testing Mode ");
    Serial.print(mode);
    switch (mode) {
      case 0: Serial.println(" (Raw Direct)"); break;
      case 1: Serial.println(" (90° CW)"); break;
      case 2: Serial.println(" (180°)"); break;
      case 3: Serial.println(" (270° CW)"); break;
      case 4: Serial.println(" (Horizontal Flip)"); break;
      case 5: Serial.println(" (Vertical Flip)"); break;
      case 6: Serial.println(" (FC-16 Transpose - Most Common!)"); break;
      case 7: Serial.println(" (FC-16 Anti-Transpose)"); break;
    }

    // Display Heart for 2.5s
    drawTransformed(HEART_MASTER, mode);
    delay(2500);

    // Display Smile for 2.5s
    drawTransformed(SMILE_MASTER, mode);
    delay(2500);

    clearMatrix();
    delay(300);
  }
}
