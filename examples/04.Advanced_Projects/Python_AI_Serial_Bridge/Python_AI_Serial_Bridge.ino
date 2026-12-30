/*
  ================================================================================
  INXH Robotics Bob Kit - ADVANCED PROJECT 3: PYTHON AI & SERIAL BRIDGE FIRMWARE
  ================================================================================
  Features:
  - High-Speed Serial Command Parser (115200 Baud).
  - Robust Serial Buffer Watchdog for clean connect/disconnect handling.
  - Fast Non-blocking Sonar distance measurement (~200cm range).
  - Hardware Telemetry & Sensor query interface (Touch, Tilt, Ultrasonic).
  - Mode 1 Upright MAX7219 8x8 LED Matrix Digit Display (Pins at TOP).
  ================================================================================
*/

#include <BobRobot.h>

BobRobot bob;

const int TOUCH_PIN  = A0;  // TTP223 Touch Switch
const int TILT_PIN   = 10;  // SW-520D Tilt Sensor
const int ECHO_PIN   = 9;  // HC-SR04 Echo
const int TRIG_PIN   = 8; // HC-SR04 Trig
const int DIN_PIN    = A3; // MAX7219 DIN
const int CS_PIN     = A2; // MAX7219 CS
const int CLK_PIN    = A1; // MAX7219 CLK

// Clear & Bold 8x8 Digit Bitmaps (0 to 9)
const byte DIGIT_PATTERNS[10][8] = {
  {0x00, 0x3C, 0x66, 0x66, 0x66, 0x66, 0x3C, 0x00}, // 0
  {0x00, 0x18, 0x38, 0x18, 0x18, 0x18, 0x7E, 0x00}, // 1
  {0x00, 0x3C, 0x66, 0x0C, 0x18, 0x30, 0x7E, 0x00}, // 2
  {0x00, 0x3C, 0x66, 0x1C, 0x06, 0x66, 0x3C, 0x00}, // 3
  {0x00, 0x0C, 0x1C, 0x3C, 0x6C, 0x7E, 0x0C, 0x00}, // 4
  {0x00, 0x7E, 0x60, 0x7C, 0x06, 0x66, 0x3C, 0x00}, // 5
  {0x00, 0x3C, 0x60, 0x7C, 0x66, 0x66, 0x3C, 0x00}, // 6
  {0x00, 0x7E, 0x06, 0x0C, 0x18, 0x30, 0x30, 0x00}, // 7
  {0x00, 0x3C, 0x66, 0x3C, 0x66, 0x66, 0x3C, 0x00}, // 8
  {0x00, 0x3C, 0x66, 0x3E, 0x06, 0x0C, 0x38, 0x00}  // 9
};

void writeRegister(byte reg, byte data) {
  digitalWrite(CS_PIN, LOW);
  delayMicroseconds(5);
  for (int i = 7; i >= 0; i--) {
    digitalWrite(CLK_PIN, LOW);
    digitalWrite(DIN_PIN, (reg & (1 << i)) ? HIGH : LOW);
    delayMicroseconds(5);
    digitalWrite(CLK_PIN, HIGH);
    delayMicroseconds(5);
  }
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

// Mode 1 Digit Display (Upright & un-mirrored with pins at TOP)
void drawDigitUpright(int digit) {
  digit = constrain(digit, 0, 9);
  const byte* raw = DIGIT_PATTERNS[digit];
  byte output[8] = {0};

  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      bool bitVal = (raw[r] >> (7 - c)) & 0x01;
      if (bitVal) {
        int newR = c, newC = 7 - r; // Mode 1 (Upright, pins at TOP)
        output[newR] |= (1 << (7 - newC));
      }
    }
  }

  for (int r = 0; r < 8; r++) {
    writeRegister(r + 1, output[r]);
  }
}

// Optimized Non-Blocking Sonar Reading (12ms Timeout = ~200cm Max Range)
float readSonarDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 12000); // Fast 12ms timeout
  if (duration == 0) return -1.0;
  
  float distanceCM = (float)duration / 58.0;
  if (distanceCM < 2.0 || distanceCM > 250.0) return -1.0;
  return distanceCM;
}

// Read TTP223 Touch Switch (Pin 7)
bool readTouchSwitch() {
  return (digitalRead(TOUCH_PIN) == HIGH);
}

// Read SW-520D Tilt Sensor (Pin 8)
bool readTiltSensor() {
  return (digitalRead(TILT_PIN) == HIGH);
}

String inputBuffer = "";
unsigned long lastCharTime = 0;

void processSerialCommand(String cmd) {
  cmd.trim();
  if (cmd.length() == 0) return;

  // 1. DIGIT COMMAND (N:0 to N:9)
  if (cmd.startsWith("N:")) {
    int digit = cmd.substring(2).toInt();
    drawDigitUpright(digit);
    Serial.print("ACK:N:"); Serial.println(digit);
  }
  // 2. EXPRESSION COMMAND (E:HAPPY, E:HEART, etc.)
  else if (cmd.startsWith("E:")) {
    String expName = cmd.substring(2);
    if (expName == "HAPPY")    bob.showExpression(EXP_HAPPY);
    else if (expName == "HEART")    bob.showExpression(EXP_HEART);
    else if (expName == "WINK")     bob.showExpression(EXP_WINK);
    else if (expName == "SURPRISE") bob.showExpression(EXP_SURPRISE);
    else if (expName == "SAD")      bob.showExpression(EXP_SAD);
    else if (expName == "ANGRY")    bob.showExpression(EXP_ANGRY);
    else if (expName == "SLEEP")    bob.showExpression(EXP_SLEEP);
    else                            bob.showExpression(EXP_NEUTRAL);
    Serial.print("ACK:E:"); Serial.println(expName);
  }
  // 3. SOUND COMMAND (S:BEEP, S:HAPPY, etc.)
  else if (cmd.startsWith("S:")) {
    String soundName = cmd.substring(2);
    if (soundName == "HAPPY")    bob.playSound(S_HAPPY);
    else if (soundName == "SAD")      bob.playSound(S_SAD);
    else if (soundName == "SURPRISE") bob.playSound(S_SURPRISE);
    else if (soundName == "ALARM")    bob.playSound(S_ALARM);
    else                              bob.playTone(1500, 80);
    Serial.print("ACK:S:"); Serial.println(soundName);
  }
  // 4. MOTION COMMAND (M:WALK_FWD, M:DANCE, etc.)
  else if (cmd.startsWith("M:")) {
    String motionName = cmd.substring(2);
    if (motionName == "WALK_FWD")    bob.walkForward(1);
    else if (motionName == "WALK_BWD") bob.walkBackward(1);
    else if (motionName == "TURN_L")   bob.turnLeft(1);
    else if (motionName == "TURN_R")   bob.turnRight(1);
    else if (motionName == "DANCE")    bob.dance();
    else {
      bob.home();
      bob.detachServos();
    }
    Serial.print("ACK:M:"); Serial.println(motionName);
  }
  // 5. HARDWARE SENSOR TELEMETRY QUERY (R:SENSORS)
  else if (cmd == "R:SENSORS") {
    bool touch = readTouchSwitch();
    bool tilt  = readTiltSensor();
    float dist = readSonarDistanceCM();

    Serial.print("{\"touch\":"); Serial.print(touch ? 1 : 0);
    Serial.print(",\"tilt\":");  Serial.print(tilt ? 1 : 0);
    Serial.print(",\"sonar\":"); Serial.print(dist, 1);
    Serial.println("}");
  }
  // 6. RESET STATE COMMAND (R:RESET)
  else if (cmd == "R:RESET") {
    inputBuffer = "";
    bob.home();
    bob.detachServos();
    bob.showExpression(EXP_NEUTRAL);
    Serial.println("ACK:RESET");
  }
}

void setup() {
  Serial.begin(115200); // High-Speed Serial for Python AI

  pinMode(TOUCH_PIN, INPUT);
  pinMode(TILT_PIN,  INPUT_PULLUP);
  pinMode(TRIG_PIN,  OUTPUT);
  pinMode(ECHO_PIN,  INPUT);

  bob.init();
  bob.showExpression(EXP_NEUTRAL);

  Serial.println("INXH_BOB_SERIAL_BRIDGE_READY");
}

void loop() {
  // Buffer Watchdog: If serial idle for >100ms with incomplete string, clear buffer
  if (inputBuffer.length() > 0 && (millis() - lastCharTime > 100)) {
    inputBuffer = "";
  }

  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    lastCharTime = millis();
    if (c == '\n' || c == '\r') {
      if (inputBuffer.length() > 0) {
        processSerialCommand(inputBuffer);
        inputBuffer = "";
      }
    } else {
      inputBuffer += c;
    }
  }
}
