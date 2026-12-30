/*
  ================================================================================
  INXH Robotics Bob Kit - Pre-Assembly Test 06: All-In-One Bench Diagnostic Test
  ================================================================================
  Purpose:
  - Complete bench-test verification of ALL Bob components simultaneously
    BEFORE physical assembly into the 3D printed robot shell.
  - Interactive Sensor Fusion Feedback:
      * Touch Sensor -> Triggers Heart Eyes on LED Matrix & happy chirp
      * Tilt Sensor  -> Triggers Fall Warning '!' & alarm tone
      * Ultrasonic   -> Live distance on Serial & radar distance display
      * 4x Servos    -> Held firmly at 90° Home ready for mechanical assembly!
  
  Full Master Wiring Table:
  --------------------------------------------------
  Component              Pins          Arduino Nano Pin
  --------------------------------------------------
  Servos (4x SG90)       Left Hip      D2
                         Right Hip     D3
                         Left Foot     D4
                         Right Foot    D5
  Piezo Buzzer           Positive (+)  D6
  Touch Switch (TTP223)  I/O (Signal)  D7
  Tilt Sensor (SW-520D)  Signal (DO)   D8
  Ultrasonic (HC-SR04)   Echo          D9
                         Trig          D10
  LED Matrix (MAX7219)   CLK           A1
                         CS / Load     A2
                         DIN           A3
  Power Rails            VCC           5V (or external 5V UBEC for servos)
                         GND           GND (Common Ground)
  --------------------------------------------------
  ================================================================================
*/

#include <Servo.h>

// Pin Definitions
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

// MAX7219 Bit-bang routines
void max7219Send(byte reg, byte data) {
  digitalWrite(CS_PIN, LOW);
  delayMicroseconds(2);
  shiftOut(DIN_PIN, CLK_PIN, MSBFIRST, reg);
  shiftOut(DIN_PIN, CLK_PIN, MSBFIRST, data);
  digitalWrite(CS_PIN, HIGH);
}

void clearMatrix() {
  for (byte r = 1; r <= 8; r++) max7219Send(r, 0x00);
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
  for (byte r = 1; r <= 8; r++) max7219Send(r, output[r - 1]);
}

// 8x8 Expressions
const byte FACE_NEUTRAL[8] = { 0x00, 0x24, 0x24, 0x00, 0x00, 0x3C, 0x00, 0x00 };
const byte FACE_HEART[8]   = { 0x00, 0x66, 0xFF, 0xFF, 0xFF, 0x7E, 0x3C, 0x18 };
const byte FACE_ALARM[8]   = { 0x18, 0x18, 0x18, 0x18, 0x18, 0x00, 0x18, 0x00 };
const byte FACE_LOOK[8]    = { 0x00, 0x36, 0x36, 0x00, 0x00, 0x18, 0x24, 0x00 };

float readSonarCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(4);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 20000); // 20ms timeout
  if (duration == 0) return -1.0;
  return (float)duration / 58.2;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Configure digital I/O
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(TOUCH_PIN,  INPUT);
  pinMode(TILT_PIN,   INPUT_PULLUP);
  pinMode(TRIG_PIN,   OUTPUT);
  pinMode(ECHO_PIN,   INPUT);
  pinMode(DIN_PIN,    OUTPUT);
  pinMode(CS_PIN,     OUTPUT);
  pinMode(CLK_PIN,    OUTPUT);

  digitalWrite(CS_PIN, HIGH);
  digitalWrite(CLK_PIN, LOW);
  digitalWrite(DIN_PIN, LOW);

  // Initialize MAX7219
  max7219Send(0x0C, 0x01); // Normal operation
  max7219Send(0x09, 0x00); // No decode
  max7219Send(0x0B, 0x07); // Scan 8 rows
  max7219Send(0x0A, 0x02); // Intensity 2 (low power safe)
  max7219Send(0x0F, 0x00); // Test off
  clearMatrix();
  drawPattern(FACE_NEUTRAL);

  // Attach and Home Servos to 90°
  servoYL.attach(PIN_YL);
  servoYR.attach(PIN_YR);
  servoRL.attach(PIN_RL);
  servoRR.attach(PIN_RR);
  servoYL.write(90);
  servoYR.write(90);
  servoRL.write(90);
  servoRR.write(90);

  Serial.println(F("================================================="));
  Serial.println(F("  INXH BOB PRE-ASSEMBLY TEST 06: FULL BENCH SUITE"));
  Serial.println(F("================================================="));
  Serial.println(F("  1. MAX7219 LED Matrix: Initialized (Neutral Eyes)"));
  Serial.println(F("  2. Servos (D2-D5)   : Locked at 90° Home"));
  Serial.println(F("  3. Touch (A0)       : Touch pad to show Heart Eyes"));
  Serial.println(F("  4. Tilt (D10)        : Tilt sensor to trigger Alarm (!)"));
  Serial.println(F("  5. Ultrasonic (D9,10): Live telemetry streaming below"));
  Serial.println(F("=================================================\n"));

  // Power-on ready chirp
  tone(BUZZER_PIN, 1200, 100);
  delay(120);
  tone(BUZZER_PIN, 1800, 150);
}

void loop() {
  bool touchActive = (digitalRead(TOUCH_PIN) == HIGH);
  bool tiltActive  = (digitalRead(TILT_PIN) == HIGH);
  float distanceCM = readSonarCM();

  // Priority 1: Tilt / Fall Alert
  if (tiltActive) {
    drawPattern(FACE_ALARM);
    tone(BUZZER_PIN, 800, 50);
    Serial.println(F("[SENSOR EVENT] >>> TILT SENSOR TRIGGERED! (Alarm Active) <<<"));
  }
  // Priority 2: Touch Pad Active
  else if (touchActive) {
    drawPattern(FACE_HEART);
    tone(BUZZER_PIN, 2000, 40);
    Serial.println(F("[SENSOR EVENT] *** TOUCH DETECTED! (Heart Eyes Active) ***"));
  }
  // Default: Proximity / Sonar Display
  else {
    if (distanceCM > 0 && distanceCM < 15.0) {
      drawPattern(FACE_LOOK);
    } else {
      drawPattern(FACE_NEUTRAL);
    }

    Serial.print(F("Telemetry -> Sonar: "));
    if (distanceCM > 0) {
      Serial.print(distanceCM, 1);
      Serial.print(F(" cm | "));
    } else {
      Serial.print(F("Out of range | "));
    }

    Serial.print(F("Touch: "));
    Serial.print(touchActive ? F("ON  | ") : F("OFF | "));

    Serial.print(F("Tilt: "));
    Serial.print(tiltActive ? F("TILTED | ") : F("UPRIGHT | "));

    Serial.println(F("Servos: 90° Locked"));
  }

  delay(120); // Responsive loop update
}
