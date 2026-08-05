/*
  MAX7219 Automatic Pin & Expression Test Sketch
  
  Goal:
  Tests 4 different Pin Combinations used in Otto/Bob Robot Kits.
  When the correct Pin combination is reached, your 8x8 LED Matrix will light up!

  Tested Configurations:
  1. Config 1: DIN=11, CS=12, CLK=13
  2. Config 2: DIN=10, CS=11, CLK=12 (Standard Otto Blockly Pinout)
  3. Config 3: DIN=12, CS=11, CLK=10 (Nano Expansion Shield)
  4. Config 4: DIN=5,  CS=6,  CLK=7  (Custom Shield)
*/

#include <Arduino.h>

// Software SPI write function for any set of 3 pins
void sendDataToPins(int dinPin, int csPin, int clkPin, byte reg, byte data) {
  digitalWrite(csPin, LOW);
  delayMicroseconds(5);

  // Send Register Address
  for (int i = 7; i >= 0; i--) {
    digitalWrite(clkPin, LOW);
    digitalWrite(dinPin, (reg & (1 << i)) ? HIGH : LOW);
    delayMicroseconds(5);
    digitalWrite(clkPin, HIGH);
    delayMicroseconds(5);
  }

  // Send Data Byte
  for (int i = 7; i >= 0; i--) {
    digitalWrite(clkPin, LOW);
    digitalWrite(dinPin, (data & (1 << i)) ? HIGH : LOW);
    delayMicroseconds(5);
    digitalWrite(clkPin, HIGH);
    delayMicroseconds(5);
  }

  digitalWrite(clkPin, LOW);
  delayMicroseconds(5);
  digitalWrite(csPin, HIGH);
  delayMicroseconds(5);
}

void initMatrixPins(int dinPin, int csPin, int clkPin) {
  pinMode(dinPin, OUTPUT);
  pinMode(csPin,  OUTPUT);
  pinMode(clkPin, OUTPUT);

  digitalWrite(csPin, HIGH);
  digitalWrite(clkPin, LOW);
  digitalWrite(dinPin, LOW);
  delay(10);

  sendDataToPins(dinPin, csPin, clkPin, 0x0F, 0x00); // Display Test OFF
  sendDataToPins(dinPin, csPin, clkPin, 0x09, 0x00); // Decode Mode: Raw
  sendDataToPins(dinPin, csPin, clkPin, 0x0B, 0x07); // Scan Limit: 8 Rows
  sendDataToPins(dinPin, csPin, clkPin, 0x0A, 0x08); // Medium-High Brightness
  sendDataToPins(dinPin, csPin, clkPin, 0x0C, 0x01); // Normal Operation ON

  // Clear
  for (int r = 1; r <= 8; r++) {
    sendDataToPins(dinPin, csPin, clkPin, r, 0x00);
  }
}

// Smile Face Bitmap
const byte SMILE[8] = {0x00, 0x24, 0x66, 0x00, 0x42, 0x24, 0x18, 0x00};

void drawPatternOnPins(int dinPin, int csPin, int clkPin, const byte bitmap[8]) {
  for (int r = 0; r < 8; r++) {
    sendDataToPins(dinPin, csPin, clkPin, r + 1, bitmap[r]);
  }
}

void setup() {
  Serial.begin(9600);
  delay(1500);
  Serial.println("\n==============================================");
  Serial.println("  MAX7219 AUTOMATIC PIN SCANNER & TESTER");
  Serial.println("  Watch your LED Matrix! When it lights up,");
  Serial.println("  check the Serial Monitor for the PIN CONFIG!");
  Serial.println("==============================================");
}

void loop() {
  // TEST CONFIG 1: DIN=11, CS=12, CLK=13
  Serial.println("\n[Testing Config 1] DIN=11, CS=12, CLK=13...");
  initMatrixPins(11, 12, 13);
  drawPatternOnPins(11, 12, 13, SMILE);
  delay(3000);

  // TEST CONFIG 2: DIN=10, CS=11, CLK=12 (Otto Blockly)
  Serial.println("[Testing Config 2] DIN=10, CS=11, CLK=12...");
  initMatrixPins(10, 11, 12);
  drawPatternOnPins(10, 11, 12, SMILE);
  delay(3000);

  // TEST CONFIG 3: DIN=12, CS=11, CLK=10 (Nano Shield)
  Serial.println("[Testing Config 3] DIN=12, CS=11, CLK=10...");
  initMatrixPins(12, 11, 10);
  drawPatternOnPins(12, 11, 10, SMILE);
  delay(3000);

  // TEST CONFIG 4: DIN=5, CS=6, CLK=7 (Custom Shield)
  Serial.println("[Testing Config 4] DIN=5, CS=6, CLK=7...");
  initMatrixPins(5, 6, 7);
  drawPatternOnPins(5, 6, 7, SMILE);
  delay(3000);
}
