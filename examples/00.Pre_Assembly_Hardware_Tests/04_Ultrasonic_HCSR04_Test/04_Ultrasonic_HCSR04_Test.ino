/*
  ================================================================================
  INXH Robotics Bob Kit - Pre-Assembly Test 04: HC-SR04 Ultrasonic Sonar Sensor
  ================================================================================
  Purpose:
  - Test both ultrasonic transducers (Transmitter 'T' and Receiver 'R') before assembly.
  - Used by Bob Robot for obstacle detection, maze navigation, and radar scanning.
  - Displays real-time distance in cm and inches with a live visual ASCII bar graph.
  
  Wiring Connection:
  --------------------------------------------------
  HC-SR04 Sensor Pin     Arduino Nano / Uno Pin
  --------------------------------------------------
  VCC                    5V (Requires stable 5V)
  GND                    GND
  TRIG (Trigger)         D8
  ECHO (Echo Return)     D9
  --------------------------------------------------
  ================================================================================
*/

const int ECHO_PIN   = 9;  // HC-SR04 Echo (Input)
const int TRIG_PIN   = 8; // HC-SR04 Trig (Output)
const int LED_PIN    = 13; // Onboard LED: Lights up if object < 15cm
const int BUZZER_PIN = 13;  // Optional buzzer chirp on close obstacle

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN,  OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);

  Serial.println(F("================================================="));
  Serial.println(F("  INXH BOB PRE-ASSEMBLY TEST 04: HC-SR04 SONAR"));
  Serial.println(F("================================================="));
  Serial.println(F("  Pin Connections:"));
  Serial.println(F("    VCC   -> 5V"));
  Serial.println(F("    GND   -> GND"));
  Serial.println(F("    TRIG  -> Pin 8"));
  Serial.println(F("    ECHO  -> Pin 9"));
  Serial.println(F("================================================="));
  Serial.println(F("  INSTRUCTIONS:"));
  Serial.println(F("  1. Point the sensor towards an open space or flat object."));
  Serial.println(F("  2. Move your hand closer (5cm) and farther away (50cm)."));
  Serial.println(F("  3. Observe live distance values and visual distance bar below."));
  Serial.println(F("=================================================\n"));
}

float measureDistanceCM() {
  // Clear trigger pin
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(4);

  // Send 10 microsecond HIGH burst
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read Echo pulse width with 25ms timeout (~400cm max range)
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000);

  if (duration == 0) {
    return -1.0; // Out of range or echo missed
  }

  // Speed of sound: 343 m/s = 29.15 us/cm (round-trip / 2 -> / 58.3)
  float distance = (float)duration / 58.2;
  return distance;
}

void printBarGraph(float cm) {
  int maxChars = 20;
  int filled = (int)(cm / 2.5); // Each block represents ~2.5cm
  if (filled > maxChars) filled = maxChars;

  Serial.print(F(" ["));
  for (int i = 0; i < maxChars; i++) {
    if (i < filled) {
      Serial.print(F("="));
    } else {
      Serial.print(F(" "));
    }
  }
  Serial.print(F("] "));
}

void loop() {
  float distanceCM = measureDistanceCM();

  if (distanceCM < 0 || distanceCM > 400.0) {
    digitalWrite(LED_PIN, LOW);
    Serial.println(F("Status: [OUT OF RANGE / NO ECHO] - Check VCC/GND wires or aim at a flat surface"));
  } else {
    float distanceInches = distanceCM / 2.54;

    Serial.print(F("Distance: "));
    if (distanceCM < 10.0) Serial.print(F(" "));
    Serial.print(distanceCM, 1);
    Serial.print(F(" cm ("));
    Serial.print(distanceInches, 1);
    Serial.print(F(" in)"));

    // Draw visual distance bar
    printBarGraph(distanceCM);

    // Close Proximity Alert (< 12 cm)
    if (distanceCM < 12.0) {
      digitalWrite(LED_PIN, HIGH);
      tone(BUZZER_PIN, 2500, 30);
      Serial.print(F(" <<< CLOSE PROXIMITY ALERT! >>>"));
    } else {
      digitalWrite(LED_PIN, LOW);
    }

    Serial.println();
  }

  delay(150); // Fast 6.6 Hz sampling rate
}
