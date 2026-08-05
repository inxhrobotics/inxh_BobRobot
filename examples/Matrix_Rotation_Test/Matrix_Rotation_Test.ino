/*
  MAX7219 8x8 Matrix Rotation & Alignment Tester
  
  Solves:
  Rotated / Misaligned facial expressions (FC-16 & Generic Module 90° Rotations).
  
  This sketch tests 4 software rotation modes:
  - Mode 0: 0° Rotation
  - Mode 1: 90° Clockwise Rotation
  - Mode 2: 180° Rotation
  - Mode 3: 270° Clockwise Rotation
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

  writeRegister(0x0F, 0x00); // Display Test OFF
  writeRegister(0x09, 0x00); // Decode Mode OFF
  writeRegister(0x0B, 0x07); // Scan Limit 8
  writeRegister(0x0A, 0x03); // Safe Low-Medium Brightness
  writeRegister(0x0C, 0x01); // Normal Operation ON

  for (int r = 1; r <= 8; r++) {
    writeRegister(r, 0x00);
  }
}

// Unrotated Happy Face Bitmap
const byte HAPPY_RAW[8] = {0x00, 0x24, 0x66, 0x00, 0x42, 0x24, 0x18, 0x00};

// Arrow Up Raw Bitmap
const byte ARROW_RAW[8] = {0x18, 0x3C, 0x7E, 0x18, 0x18, 0x18, 0x18, 0x00};

// Rotate 8x8 Bitmap by 0°, 90°, 180°, or 270°
void drawRotated(const byte raw[8], int rotationMode) {
  byte output[8] = {0};

  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      bool bitVal = (raw[r] >> (7 - c)) & 0x01;
      if (bitVal) {
        int newR = r, newC = c;
        if (rotationMode == 1) { // 90° Clockwise
          newR = c;
          newC = 7 - r;
        } else if (rotationMode == 2) { // 180°
          newR = 7 - r;
          newC = 7 - c;
        } else if (rotationMode == 3) { // 270° Clockwise
          newR = 7 - c;
          newC = r;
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
  Serial.println("\n==============================================");
  Serial.println("  MAX7219 MATRIX ROTATION ALIGNMENT TEST");
  Serial.println("  Observe Bob's face matrix!");
  Serial.println("==============================================");

  initMatrix();
}

void loop() {
  // Mode 0: 0° Rotation
  Serial.println("\n[Rotation Mode 0] Raw 0° Rotation");
  drawRotated(HAPPY_RAW, 0);
  delay(3000);

  // Mode 1: 90° Clockwise
  Serial.println("[Rotation Mode 1] 90° Clockwise Rotation");
  drawRotated(HAPPY_RAW, 1);
  delay(3000);

  // Mode 2: 180°
  Serial.println("[Rotation Mode 2] 180° Rotation");
  drawRotated(HAPPY_RAW, 2);
  delay(3000);

  // Mode 3: 270° Clockwise
  Serial.println("[Rotation Mode 3] 270° Clockwise Rotation");
  drawRotated(HAPPY_RAW, 3);
  delay(3000);
}
