/*
  Interactive Sensors, Buzzer & Low-Brightness Matrix Test Sketch
  
  Pin Assignments:
  - Piezo Buzzer        : Digital Pin 6
  - TTP223 Touch Sensor : Digital Pin 7
  - SW-520D Tilt Sensor  : Digital Pin 8 (Internal Pullup)
  - HC-SR04 Echo        : Digital Pin 9
  - HC-SR04 Trig        : Digital Pin 10
  - MAX7219 DIN         : Digital Pin 11
  - MAX7219 CS          : Digital Pin 12
  - MAX7219 CLK         : Digital Pin 13

  Interactive Logic:
  1. Low-Brightness Display (0x0A = 0x00) for zero power brownout resets.
  2. Touch TTP223 -> Plays crisp audible Buzz/Beep + Displays Happy Face & Heart!
  3. Tilt SW-520D -> Plays Alarm Siren Beep + Displays Alert/Angry Face!
  4. Hand Proximity (< 15cm) -> Plays Surprised Tone + Displays Surprised Eyes!
  5. Idle -> Quiet & Neutral Expression.
*/

#include <Arduino.h>

const int BUZZER_PIN = 6;
const int TOUCH_PIN  = 7;
const int TILT_PIN   = 8;
const int ECHO_PIN   = 9;
const int TRIG_PIN   = 10;

const int DIN_PIN    = 11;
const int CS_PIN     = 12;
const int CLK_PIN    = 13;

// Lock Transformation Mode to Mode 2 (180° Rotation)
const int MATRIX_TRANSFORM_MODE = 2;

// Write to MAX7219 Register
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
  writeRegister(0x0A, 0x00); // MINIMUM BRIGHTNESS (0/15) - Low Power & Rock Solid!
  writeRegister(0x0C, 0x01); // Normal Operation ON

  for (int r = 1; r <= 8; r++) {
    writeRegister(r, 0x00);
  }
}

// Transformed Bitmap Display
void drawTransformed(const byte raw[8]) {
  byte output[8] = {0};

  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      bool bitVal = (raw[r] >> (7 - c)) & 0x01;
      if (bitVal) {
        int newR = r, newC = c;
        switch (MATRIX_TRANSFORM_MODE) {
          case 0: newR = r; newC = c; break;
          case 1: newR = c; newC = 7 - r; break;
          case 2: newR = 7 - r; newC = 7 - c; break; // Mode 2 (180° Locked)
          case 3: newR = 7 - c; newC = r; break;
        }
        output[newR] |= (1 << (7 - newC));
      }
    }
  }

  for (int r = 0; r < 8; r++) {
    writeRegister(r + 1, output[r]);
  }
}

// Expressions
const byte NEUTRAL[8]  = {0x00, 0x66, 0x66, 0x00, 0x00, 0x3C, 0x00, 0x00};
const byte HAPPY[8]    = {0x00, 0x24, 0x66, 0x00, 0x42, 0x24, 0x18, 0x00};
const byte ANGRY[8]    = {0x00, 0x42, 0x24, 0x00, 0x3C, 0x42, 0x00, 0x00};
const byte SURPRISE[8] = {0x00, 0x66, 0x66, 0x00, 0x18, 0x24, 0x18, 0x00};
const byte HEART[8]    = {0x00, 0x66, 0xFF, 0xFF, 0x7E, 0x3C, 0x18, 0x00};

// Buzzer Tones
void playBeep(int frequency, int durationMs) {
  tone(BUZZER_PIN, frequency, durationMs);
  delay(durationMs);
  noTone(BUZZER_PIN);
}

void playTouchTune() {
  playBeep(1200, 80);
  delay(30);
  playBeep(1800, 120);
}

void playAlarmTune() {
  playBeep(2200, 80);
  delay(30);
  playBeep(1500, 80);
}

// Ultrasonic Measurement
float getDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1.0;
  return (duration / 58.0);
}

void setup() {
  Serial.begin(9600);
  delay(1500);

  Serial.println("=================================================");
  Serial.println("  INTERACTIVE SENSORS, BUZZER & DISPLAY TEST");
  Serial.println("  Matrix set to MINIMUM BRIGHTNESS (0x0A = 0x00)");
  Serial.println("=================================================");

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(TOUCH_PIN,  INPUT);
  pinMode(TILT_PIN,   INPUT_PULLUP);
  pinMode(TRIG_PIN,   OUTPUT);
  pinMode(ECHO_PIN,   INPUT);

  digitalWrite(TRIG_PIN, LOW);
  initMatrix();

  // Startup Connection Sound & Expression
  drawTransformed(HAPPY);
  playTouchTune();
  delay(1000);
  drawTransformed(NEUTRAL);
}

void loop() {
  bool touchState = (digitalRead(TOUCH_PIN) == HIGH);
  bool tiltState  = (digitalRead(TILT_PIN) == HIGH);
  float dist      = getDistanceCM();

  // Serial Monitor Status
  Serial.print("Touch: ");
  Serial.print(touchState ? "YES " : "NO  ");
  Serial.print("| Tilt: ");
  Serial.print(tiltState ? "YES " : "NO  ");
  Serial.print("| Dist: ");
  if (dist > 0) {
    Serial.print(dist, 1);
    Serial.println(" cm");
  } else {
    Serial.println("-- cm");
  }

  // EVENT 1: TOUCH SENSOR ACTIVATED (TTP223)
  if (touchState) {
    Serial.println(">>> EVENT: TOUCH DETECTED! Buzzing + Happy Heart Display!");
    drawTransformed(HEART);
    playTouchTune();
    delay(500);
    drawTransformed(NEUTRAL);
    return;
  }

  // EVENT 2: TILT SENSOR ACTIVATED (SW-520D)
  if (tiltState) {
    Serial.println(">>> EVENT: TILT DETECTED! Warning Alarm + Angry Face!");
    drawTransformed(ANGRY);
    playAlarmTune();
    delay(500);
    drawTransformed(NEUTRAL);
    return;
  }

  // EVENT 3: ULTRASONIC CLOSE PROXIMITY (< 15 cm)
  if (dist > 0 && dist < 15.0) {
    Serial.println(">>> EVENT: HAND CLOSE! Surprised Face + Chirp!");
    drawTransformed(SURPRISE);
    playBeep(1500, 60);
    delay(300);
    drawTransformed(NEUTRAL);
    return;
  }

  // DEFAULT IDLE STATE
  drawTransformed(NEUTRAL);
  delay(150);
}
