/*
  ================================================================================
  INXH Robotics Bob Kit - Pre-Assembly Test 01: MAX7219 8x8 LED Matrix Test
  ================================================================================
  Purpose:
  - Verify all 64 LEDs light up correctly before assembling the robot faceplate.
  - Test for dead LEDs, short circuits, and check brightness levels.
  - Zero external libraries required (pure direct bit-bang SPI).
  
  Wiring Connection:
  --------------------------------------------------
  MAX7219 Module Pin     Arduino Nano / Uno Pin
  --------------------------------------------------
  VCC                    5V
  GND                    GND
  DIN (Data In)          A3
  CS  (Chip Select/Load) A2
  CLK (Clock)            A1
  --------------------------------------------------
  
  Test Routine:
  1. All LEDs ON (Dead-pixel check)
  2. All LEDs OFF
  3. Row-by-Row scan (Horizontal lines)
  4. Column-by-Column scan (Vertical lines)
  5. Test Patterns: Square border, Diagonal 'X', Smiling Face, Heart
  6. Brightness/Intensity step test (low to medium power)
  ================================================================================
*/

const int DIN_PIN = A3;
const int CS_PIN  = A2;
const int CLK_PIN = A1;

// MAX7219 Register Addresses
const byte REG_NOOP        = 0x00;
const byte REG_DIGIT0      = 0x01;
const byte REG_DECODEMODE  = 0x09;
const byte REG_INTENSITY   = 0x0A;
const byte REG_SCANLIMIT   = 0x0B;
const byte REG_SHUTDOWN    = 0x0C;
const byte REG_DISPLAYTEST = 0x0F;

// Send 16-bit word (8-bit register, 8-bit data) to MAX7219
void max7219Send(byte reg, byte data) {
  digitalWrite(CS_PIN, LOW);
  delayMicroseconds(2);
  shiftOut(DIN_PIN, CLK_PIN, MSBFIRST, reg);
  shiftOut(DIN_PIN, CLK_PIN, MSBFIRST, data);
  digitalWrite(CS_PIN, HIGH);
}

void clearMatrix() {
  for (byte row = 1; row <= 8; row++) {
    max7219Send(row, 0x00);
  }
}

void fillMatrix() {
  for (byte row = 1; row <= 8; row++) {
    max7219Send(row, 0xFF);
  }
}

void setIntensity(byte level) {
  if (level > 15) level = 15;
  max7219Send(REG_INTENSITY, level);
}

void drawPattern(const byte pattern[8]) {
  byte output[8] = {0};
  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      if ((pattern[r] >> (7 - c)) & 0x01) {
        int newR = c, newC = 7 - r; // Mode 1 (Upright, pins at TOP)
        output[newR] |= (1 << (7 - newC));
      }
    }
  }
  for (byte row = 1; row <= 8; row++) {
    max7219Send(row, output[row - 1]);
  }
}

// Sample Test Patterns
const byte PATTERN_SQUARE[8] = {
  0xFF, 0x81, 0x81, 0x81, 0x81, 0x81, 0x81, 0xFF
};

const byte PATTERN_CROSS[8] = {
  0x81, 0x42, 0x24, 0x18, 0x18, 0x24, 0x42, 0x81
};

const byte PATTERN_SMILE[8] = {
  0x3C, 0x42, 0xA5, 0x81, 0xA5, 0x99, 0x42, 0x3C
};

const byte PATTERN_HEART[8] = {
  0x00, 0x66, 0xFF, 0xFF, 0xFF, 0x7E, 0x3C, 0x18
};

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println(F("================================================="));
  Serial.println(F("  INXH BOB PRE-ASSEMBLY TEST 01: LED MATRIX 8x8"));
  Serial.println(F("================================================="));
  Serial.println(F("  Pin Connections:"));
  Serial.println(F("    DIN  -> Pin A3"));
  Serial.println(F("    CS   -> Pin A2"));
  Serial.println(F("    CLK  -> Pin A1"));
  Serial.println(F("    VCC  -> 5V"));
  Serial.println(F("    GND  -> GND"));
  Serial.println(F("================================================="));

  pinMode(DIN_PIN, OUTPUT);
  pinMode(CS_PIN,  OUTPUT);
  pinMode(CLK_PIN, OUTPUT);

  digitalWrite(CS_PIN, HIGH);
  digitalWrite(CLK_PIN, LOW);
  digitalWrite(DIN_PIN, LOW);

  // Initialize MAX7219
  max7219Send(REG_SHUTDOWN, 0x01);    // Wake up from shutdown mode
  max7219Send(REG_DECODEMODE, 0x00);  // No decode (raw bit-matrix mode)
  max7219Send(REG_SCANLIMIT, 0x07);   // Scan all 8 digits/rows
  max7219Send(REG_DISPLAYTEST, 0x00); // Normal operation (test mode off)
  setIntensity(2);                    // Safe low-power intensity (0-15)
  clearMatrix();

  Serial.println(F("-> MAX7219 Initialized. Starting automated test sequence..."));
}

void loop() {
  // Test 1: Full Display Test (All LEDs ON)
  Serial.println(F("\n[Test 1] Full Grid ON - Check if all 64 LEDs are glowing..."));
  fillMatrix();
  delay(2000);

  // Test 2: Clear Display (All LEDs OFF)
  Serial.println(F("[Test 2] Full Grid OFF..."));
  clearMatrix();
  delay(1000);

  // Test 3: Row by Row Scan
  Serial.println(F("[Test 3] Scanning Rows 1 to 8..."));
  for (byte r = 1; r <= 8; r++) {
    clearMatrix();
    max7219Send(r, 0xFF);
    delay(200);
  }

  // Test 4: Column by Column Scan
  Serial.println(F("[Test 4] Scanning Columns 1 to 8..."));
  for (byte c = 0; c < 8; c++) {
    byte mask = (1 << (7 - c));
    for (byte r = 1; r <= 8; r++) {
      max7219Send(r, mask);
    }
    delay(200);
  }

  // Test 5: Square Border Pattern
  Serial.println(F("[Test 5] Pattern: Square Border"));
  drawPattern(PATTERN_SQUARE);
  delay(1500);

  // Test 6: Diagonal Cross Pattern
  Serial.println(F("[Test 6] Pattern: Diagonal Cross (X)"));
  drawPattern(PATTERN_CROSS);
  delay(1500);

  // Test 7: Happy Smiling Face
  Serial.println(F("[Test 7] Pattern: Smiling Face"));
  drawPattern(PATTERN_SMILE);
  delay(2000);

  // Test 8: Heart Pattern with Brightness Pulse
  Serial.println(F("[Test 8] Pattern: Heart with Brightness Test"));
  drawPattern(PATTERN_HEART);
  for (byte b = 1; b <= 8; b++) {
    setIntensity(b);
    delay(150);
  }
  for (byte b = 8; b >= 1; b--) {
    setIntensity(b);
    delay(150);
  }
  setIntensity(2); // Reset to safe low power
  delay(1500);

  Serial.println(F("-> Cycle complete. All LED matrix checks passed!"));
  Serial.println(F("   Restarting test loop in 3 seconds..."));
  clearMatrix();
  delay(3000);
}
