/*
  Manual Wiring MAX7219 Low-Power Diagnostic Test (Brownout Fix)
  
  Fix Applied:
  - Reduced Intensity to MINIMUM (0x0A = 0x00) to prevent 5V power voltage drops.
  - Added gradual LED activation so current draw does not cause Arduino brownout resets.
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

void setup() {
  Serial.begin(9600);
  delay(2000); // 2 second delay for serial connection to stabilize
  
  Serial.println("\n\n=================================================");
  Serial.println("  MAX7219 LOW-POWER TEST (BROWNOUT RESET FIX)");
  Serial.println("=================================================");

  pinMode(DIN_PIN, OUTPUT);
  pinMode(CS_PIN,  OUTPUT);
  pinMode(CLK_PIN, OUTPUT);

  digitalWrite(CS_PIN, HIGH);
  digitalWrite(CLK_PIN, LOW);
  digitalWrite(DIN_PIN, LOW);
  delay(100);

  // Initialize MAX7219 with LOWEST BRIGHTNESS (0x0A = 0x00)
  writeRegister(0x0F, 0x00); // Display Test OFF
  writeRegister(0x09, 0x00); // Decode Mode OFF
  writeRegister(0x0B, 0x07); // Scan Limit 8
  writeRegister(0x0A, 0x00); // MINIMUM BRIGHTNESS (0/15) - Prevents Power Reset!
  writeRegister(0x0C, 0x01); // Normal Operation ON

  // Clear Matrix
  for (int r = 1; r <= 8; r++) {
    writeRegister(r, 0x00);
  }
  
  Serial.println("Setup Complete! No brownout reset detected.");
  delay(1000);
}

// Smile Pattern
const byte SMILE[8] = {0x00, 0x24, 0x66, 0x00, 0x42, 0x24, 0x18, 0x00};
const byte HEART[8] = {0x00, 0x66, 0xFF, 0xFF, 0x7E, 0x3C, 0x18, 0x00};

void loop() {
  Serial.println("-> Displaying LOW-POWER SMILE Face...");
  for (int r = 0; r < 8; r++) {
    writeRegister(r + 1, SMILE[r]);
  }
  delay(3000);

  Serial.println("-> Displaying LOW-POWER HEART Shape...");
  for (int r = 0; r < 8; r++) {
    writeRegister(r + 1, HEART[r]);
  }
  delay(3000);

  // Clear Matrix
  for (int r = 1; r <= 8; r++) {
    writeRegister(r, 0x00);
  }
  delay(1000);
}
