/*
  MAX7219 8x8 LED Matrix Test (Fail-Safe Version)
  
  Solves:
  1. Serial Monitor garbage text (adds setup delay & clean 9600/115200 baud).
  2. Brownout Reset fix (gradual brightness 0x03 instead of sudden 64-LED max power spike).
  3. Low-frequency robust bit-banging for MAX7219 clones.
*/

#include <Arduino.h>

// Pin Definitions
const int DIN_PIN = 11; // Data In
const int CS_PIN  = 12; // Chip Select / Load
const int CLK_PIN = 13; // Clock

// Ultra-Reliable Software SPI Write for MAX7219
void sendMAX7219(byte reg, byte data) {
  digitalWrite(CS_PIN, LOW);
  delayMicroseconds(5);

  // Send Register Address
  for (int i = 7; i >= 0; i--) {
    digitalWrite(CLK_PIN, LOW);
    digitalWrite(DIN_PIN, (reg & (1 << i)) ? HIGH : LOW);
    delayMicroseconds(5);
    digitalWrite(CLK_PIN, HIGH);
    delayMicroseconds(5);
  }

  // Send Data Byte
  for (int i = 7; i >= 0; i--) {
    digitalWrite(CLK_PIN, LOW);
    digitalWrite(DIN_PIN, (data & (1 << i)) ? HIGH : LOW);
    delayMicroseconds(5);
    digitalWrite(CLK_PIN, HIGH);
    delayMicroseconds(5);
  }

  digitalWrite(CLK_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(CS_PIN, HIGH);
  delayMicroseconds(5);
}

void setup() {
  // 1. Initialize Serial Communication with a safe pause
  Serial.begin(9600);
  delay(1500); // 1.5s delay gives Arduino USB serial time to stabilize
  
  Serial.println("\n\n=================================");
  Serial.println("  Bob MAX7219 Matrix Fail-Safe Test");
  Serial.println("=================================");

  // 2. Setup Pin Modes
  pinMode(DIN_PIN, OUTPUT);
  pinMode(CS_PIN,  OUTPUT);
  pinMode(CLK_PIN, OUTPUT);

  digitalWrite(CS_PIN, HIGH);
  digitalWrite(CLK_PIN, LOW);
  digitalWrite(DIN_PIN, LOW);
  delay(100);

  // 3. Initialize MAX7219 Registers Step-by-Step
  Serial.println("1. Initializing MAX7219 registers...");
  sendMAX7219(0x0F, 0x00); // Display Test OFF
  sendMAX7219(0x09, 0x00); // Decode Mode: Raw Matrix
  sendMAX7219(0x0B, 0x07); // Scan Limit: All 8 Rows (0-7)
  sendMAX7219(0x0A, 0x04); // Intensity: Low-Medium (prevents power brownout)
  sendMAX7219(0x0C, 0x01); // Shutdown: Normal Operation ON

  // 4. Clear Matrix
  for (int row = 1; row <= 8; row++) {
    sendMAX7219(row, 0x00);
  }
  
  Serial.println("2. Setup Complete! Matrix initialized.");
  delay(1000);
}

// Facial Expression Arrays
const byte SMILE[8] = {0x00, 0x24, 0x66, 0x00, 0x42, 0x24, 0x18, 0x00};
const byte HEART[8] = {0x00, 0x66, 0xFF, 0xFF, 0x7E, 0x3C, 0x18, 0x00};
const byte WINK[8]  = {0x00, 0x24, 0x60, 0x00, 0x42, 0x24, 0x18, 0x00};

void displayFrame(const byte frame[8]) {
  for (int i = 0; i < 8; i++) {
    sendMAX7219(i + 1, frame[i]);
  }
}

void loop() {
  // TEST 1: Row-by-Row Fill
  Serial.println("-> Running Row-by-Row Fill...");
  for (int r = 1; r <= 8; r++) {
    sendMAX7219(r, 0xFF); // Turn ON row r
    delay(200);
  }
  delay(1000);

  // Clear
  for (int r = 1; r <= 8; r++) {
    sendMAX7219(r, 0x00);
  }
  delay(500);

  // TEST 2: Display Smile Face
  Serial.println("-> Displaying SMILE Expression...");
  displayFrame(SMILE);
  delay(2500);

  // TEST 3: Display Heart Shape
  Serial.println("-> Displaying HEART Expression...");
  displayFrame(HEART);
  delay(2500);

  // TEST 4: Display Wink Face
  Serial.println("-> Displaying WINK Expression...");
  displayFrame(WINK);
  delay(2500);
}
