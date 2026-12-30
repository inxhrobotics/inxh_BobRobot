/*
  ================================================================================
  INXH Robotics Bob Kit - GUI Hardware Tester Bridge Firmware
  ================================================================================
  Works with: bob_hardware_tester.py (Desktop GUI App)
  Features:
  - Dynamic runtime pin reconfiguration via Serial (supports D2-D13 and A0-A5).
  - Manual Servo angle control (0° to 180°), Home (90°), and Sweep test.
  - MAX7219 8x8 LED Matrix test patterns, row/column scan, and brightness (0-15).
  - Piezo Buzzer frequency & duration testing.
  - Real-time Ultrasonic (HC-SR04), Tilt (SW-520D), and Touch (TTP223) telemetry.
  - Baudrate: 115200
  ================================================================================
*/

#include <Servo.h>

// Default Pins: v2.0 OttoBlockly Architecture (A0=14, A1=15, A2=16, A3=17)
int pinYL     = 2;
int pinYR     = 3;
int pinRL     = 4;
int pinRR     = 5;
int pinBuzzer = 13;
int pinTrig   = 8;
int pinEcho   = 9;
int pinTilt   = 10;
int pinTouch  = 14; // A0
int pinDin    = 17; // A3
int pinCs     = 16; // A2
int pinClk    = 15; // A1

Servo servos[4];
int servoAngles[4] = {90, 90, 90, 90};

String inputBuffer = "";
unsigned long lastCharTime = 0;

// Patterns for MAX7219
const byte PAT_SQUARE[8] = {0xFF, 0x81, 0x81, 0x81, 0x81, 0x81, 0x81, 0xFF};
const byte PAT_CROSS[8]  = {0x81, 0x42, 0x24, 0x18, 0x18, 0x24, 0x42, 0x81};
const byte PAT_SMILE[8]  = {0x3C, 0x42, 0xA5, 0x81, 0xA5, 0x99, 0x42, 0x3C};
const byte PAT_HEART[8]  = {0x00, 0x66, 0xFF, 0xFF, 0xFF, 0x7E, 0x3C, 0x18};
const byte PAT_HAPPY[8]  = {0x00, 0x24, 0x24, 0x00, 0x42, 0x3C, 0x00, 0x00};
const byte PAT_SAD[8]    = {0x00, 0x24, 0x24, 0x00, 0x00, 0x3C, 0x42, 0x00};
const byte PAT_ANGRY[8]  = {0x42, 0x24, 0x24, 0x00, 0x00, 0x3C, 0x42, 0x00};

void max7219Send(byte reg, byte data) {
  digitalWrite(pinCs, LOW);
  delayMicroseconds(5);
  shiftOut(pinDin, pinClk, MSBFIRST, reg);
  shiftOut(pinDin, pinClk, MSBFIRST, data);
  digitalWrite(pinCs, HIGH);
}

void initMatrix() {
  pinMode(pinDin, OUTPUT);
  pinMode(pinCs, OUTPUT);
  pinMode(pinClk, OUTPUT);
  digitalWrite(pinCs, HIGH);
  digitalWrite(pinClk, LOW);
  digitalWrite(pinDin, LOW);

  max7219Send(0x0F, 0x00); // Display test OFF
  max7219Send(0x09, 0x00); // Decode mode OFF
  max7219Send(0x0A, 0x02); // Low-power default brightness
  max7219Send(0x0B, 0x07); // Scan all 8 rows
  max7219Send(0x0C, 0x01); // Normal operation
  for (byte r = 1; r <= 8; r++) max7219Send(r, 0x00);
}

void drawMatrix(const byte pat[8]) {
  byte output[8] = {0};
  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      if ((pat[r] >> (7 - c)) & 0x01) {
        int newR = c, newC = 7 - r; // Mode 1 (Upright, pins at TOP)
        output[newR] |= (1 << (7 - newC));
      }
    }
  }
  for (byte r = 1; r <= 8; r++) {
    max7219Send(r, output[r - 1]);
  }
}

void detachServos() {
  for (int i = 0; i < 4; i++) {
    if (servos[i].attached()) {
      servos[i].detach();
    }
  }
}

void ensureServosAttached() {
  int servoPins[4] = {pinYL, pinYR, pinRL, pinRR};
  for (int i = 0; i < 4; i++) {
    if (!servos[i].attached()) {
      servos[i].attach(servoPins[i]);
    }
  }
}

void applyHardwarePins() {
  // Keep servos detached at startup to save power unless a servo test runs
  detachServos();

  pinMode(pinBuzzer, OUTPUT);
  pinMode(pinTrig, OUTPUT);
  digitalWrite(pinTrig, LOW);
  pinMode(pinEcho, INPUT);
  pinMode(pinTilt, INPUT_PULLUP);
  pinMode(pinTouch, INPUT);

  initMatrix();
}

float readSonarCM() {
  digitalWrite(pinTrig, LOW);
  delayMicroseconds(4);
  digitalWrite(pinTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(pinTrig, LOW);
  unsigned long duration = pulseIn(pinEcho, HIGH, 20000); // 20ms timeout (~340cm)
  if (duration == 0) return -1.0;
  return (float)duration / 58.2;
}

void handleCommand(String cmd) {
  cmd.trim();
  if (cmd.length() == 0) return;

  if (cmd == "PING") {
    Serial.println(F("PONG:BOB_TESTER"));
    return;
  }

  // PINS:yl,yr,rl,rr,buz,trig,echo,tilt,touch,din,cs,clk
  if (cmd.startsWith("PINS:")) {
    String rest = cmd.substring(5);
    int vals[12];
    int idx = 0;
    int start = 0;
    while (idx < 12) {
      int comma = rest.indexOf(',', start);
      if (comma == -1) {
        vals[idx++] = rest.substring(start).toInt();
        break;
      } else {
        vals[idx++] = rest.substring(start, comma).toInt();
        start = comma + 1;
      }
    }
    if (idx == 12) {
      pinYL = vals[0]; pinYR = vals[1]; pinRL = vals[2]; pinRR = vals[3];
      pinBuzzer = vals[4]; pinTrig = vals[5]; pinEcho = vals[6];
      pinTilt = vals[7]; pinTouch = vals[8];
      pinDin = vals[9]; pinCs = vals[10]; pinClk = vals[11];
      applyHardwarePins();
      Serial.println(F("ACK:PINS"));
    } else {
      Serial.println(F("ERR:PINS_FORMAT"));
    }
    return;
  }

  // SV:<idx|ALL>:<angle>
  if (cmd.startsWith("SV:")) {
    ensureServosAttached();
    int c1 = cmd.indexOf(':', 3);
    if (c1 > 3) {
      String target = cmd.substring(3, c1);
      int angle = constrain(cmd.substring(c1 + 1).toInt(), 0, 180);
      if (target == "ALL") {
        for (int i = 0; i < 4; i++) {
          servoAngles[i] = angle;
          servos[i].write(angle);
        }
      } else {
        int sIdx = target.toInt();
        if (sIdx >= 0 && sIdx < 4) {
          servoAngles[sIdx] = angle;
          servos[sIdx].write(angle);
        }
      }
      Serial.print(F("ACK:SV:"));
      Serial.print(target);
      Serial.print(F(":"));
      Serial.println(angle);
    }
    return;
  }

  if (cmd == "SV_HOME") {
    ensureServosAttached();
    for (int i = 0; i < 4; i++) {
      servoAngles[i] = 90;
      servos[i].write(90);
    }
    Serial.println(F("ACK:SV_HOME"));
    return;
  }

  if (cmd == "SV_DETACH") {
    detachServos();
    Serial.println(F("ACK:SV_DETACH"));
    return;
  }

  if (cmd == "SV_SWEEP") {
    ensureServosAttached();
    for (int a = 90; a <= 120; a += 2) {
      for (int i = 0; i < 4; i++) servos[i].write(a);
      delay(15);
    }
    for (int a = 120; a >= 60; a -= 2) {
      for (int i = 0; i < 4; i++) servos[i].write(a);
      delay(15);
    }
    for (int a = 60; a <= 90; a += 2) {
      for (int i = 0; i < 4; i++) servos[i].write(a);
      delay(15);
    }
    for (int i = 0; i < 4; i++) servoAngles[i] = 90;
    Serial.println(F("ACK:SV_SWEEP"));
    return;
  }

  // BZ:<freq>:<durMs>
  if (cmd.startsWith("BZ:")) {
    int c1 = cmd.indexOf(':', 3);
    if (c1 > 3) {
      unsigned int freq = (unsigned int)cmd.substring(3, c1).toInt();
      unsigned long dur = (unsigned long)cmd.substring(c1 + 1).toInt();
      if (freq > 0 && dur > 0) {
        tone(pinBuzzer, freq, dur);
      }
      Serial.println(F("ACK:BZ"));
    }
    return;
  }

  if (cmd == "BZ_OFF") {
    noTone(pinBuzzer);
    Serial.println(F("ACK:BZ_OFF"));
    return;
  }

  // MX:*
  if (cmd == "MX:FILL") {
    for (byte r = 1; r <= 8; r++) max7219Send(r, 0xFF);
    Serial.println(F("ACK:MX:FILL"));
    return;
  }
  if (cmd == "MX:CLEAR") {
    for (byte r = 1; r <= 8; r++) max7219Send(r, 0x00);
    Serial.println(F("ACK:MX:CLEAR"));
    return;
  }
  if (cmd.startsWith("MX:INT:")) {
    byte lvl = (byte)constrain(cmd.substring(7).toInt(), 0, 15);
    max7219Send(0x0A, lvl);
    Serial.print(F("ACK:MX:INT:"));
    Serial.println(lvl);
    return;
  }
  if (cmd == "MX:SCAN") {
    for (byte r = 1; r <= 8; r++) {
      for (byte k = 1; k <= 8; k++) max7219Send(k, 0x00);
      max7219Send(r, 0xFF);
      delay(90);
    }
    for (byte c = 0; c < 8; c++) {
      byte mask = (1 << (7 - c));
      for (byte r = 1; r <= 8; r++) max7219Send(r, mask);
      delay(90);
    }
    for (byte r = 1; r <= 8; r++) max7219Send(r, 0x00);
    Serial.println(F("ACK:MX:SCAN"));
    return;
  }
  if (cmd.startsWith("MX:EXP:")) {
    String exp = cmd.substring(7);
    if (exp == "HEART")       drawMatrix(PAT_HEART);
    else if (exp == "SMILE")  drawMatrix(PAT_SMILE);
    else if (exp == "HAPPY")  drawMatrix(PAT_HAPPY);
    else if (exp == "SAD")    drawMatrix(PAT_SAD);
    else if (exp == "ANGRY")  drawMatrix(PAT_ANGRY);
    else if (exp == "CROSS")  drawMatrix(PAT_CROSS);
    else if (exp == "SQUARE") drawMatrix(PAT_SQUARE);
    Serial.print(F("ACK:MX:EXP:"));
    Serial.println(exp);
    return;
  }

  // READ
  if (cmd == "READ") {
    int touchVal = (digitalRead(pinTouch) == HIGH) ? 1 : 0;
    int tiltVal  = (digitalRead(pinTilt) == HIGH) ? 1 : 0;
    float sonar  = readSonarCM();
    Serial.print(F("{\"touch\":"));
    Serial.print(touchVal);
    Serial.print(F(",\"tilt\":"));
    Serial.print(tiltVal);
    Serial.print(F(",\"sonar\":"));
    Serial.print(sonar, 1);
    Serial.println(F("}"));
    return;
  }
}

void setup() {
  Serial.begin(115200);
  applyHardwarePins();
  Serial.println(F("BOB_TESTER_READY"));
}

void loop() {
  if (inputBuffer.length() > 0 && (millis() - lastCharTime > 120)) {
    inputBuffer = "";
  }
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    lastCharTime = millis();
    if (c == '\n' || c == '\r') {
      if (inputBuffer.length() > 0) {
        handleCommand(inputBuffer);
        inputBuffer = "";
      }
    } else {
      inputBuffer += c;
    }
  }
}
