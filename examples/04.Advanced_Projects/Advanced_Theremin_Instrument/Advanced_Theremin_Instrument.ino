/*
  ================================================================================
  INXH Robotics Bob Kit - ADVANCED PROJECT 2: ULTRASONIC THEREMIN INSTRUMENT
  ================================================================================
  Educational Focus:
  - Converts hand distance (5cm to 35cm) into musical notes (C5 to C6).
  - Renders a dynamic equalizer bar graph on MAX7219 matrix matching the pitch!
  - Touch TTP223 transposes notes 1 octave higher!
  ================================================================================
*/

#include <Arduino.h>

const int BUZZER_PIN = 13;
const int TOUCH_PIN  = A0;
const int ECHO_PIN   = 9;
const int TRIG_PIN   = 8;
const int DIN_PIN    = A1;
const int CS_PIN     = A2;
const int CLK_PIN    = A3;

const int SCALE_NOTES[8] = {523, 587, 659, 698, 784, 880, 988, 1047};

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
  pinMode(DIN_PIN, OUTPUT); pinMode(CS_PIN, OUTPUT); pinMode(CLK_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);
  writeRegister(0x0F, 0x00); writeRegister(0x09, 0x00);
  writeRegister(0x0B, 0x07); writeRegister(0x0A, 0x01);
  writeRegister(0x0C, 0x01);
  for (int r = 1; r <= 8; r++) writeRegister(r, 0x00);
}

void drawEqualizer(int level) {
  level = constrain(level, 0, 8);
  byte barMask = 0x00;
  for (int b = 0; b < level; b++) {
    barMask |= (1 << b);
  }
  for (int r = 1; r <= 8; r++) {
    writeRegister(r, barMask);
  }
}

float getDistanceCM() {
  digitalWrite(TRIG_PIN, LOW); delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1.0;
  return (duration / 58.0);
}

void setup() {
  Serial.begin(9600);
  delay(1000);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(TOUCH_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  initMatrix();
  Serial.println("=================================================");
  Serial.println("  BOB ADVANCED ULTRASONIC THEREMIN INSTRUMENT");
  Serial.println("=================================================");
}

void loop() {
  float dist = getDistanceCM();
  bool isTouched = (digitalRead(TOUCH_PIN) == HIGH);

  if (dist > 4.0 && dist < 36.0) {
    int noteIndex = map((int)dist, 5, 35, 0, 7);
    noteIndex = constrain(noteIndex, 0, 7);

    int frequency = SCALE_NOTES[noteIndex];
    if (isTouched) frequency *= 2;

    tone(BUZZER_PIN, frequency);
    drawEqualizer(noteIndex + 1);

    Serial.print("Distance: "); Serial.print(dist, 1);
    Serial.print(" cm | Freq: "); Serial.print(frequency); Serial.println(" Hz");
  } else {
    noTone(BUZZER_PIN);
    drawEqualizer(0);
  }

  delay(60);
}
