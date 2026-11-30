/*
  ================================================================================
  INXH Robotics Bob Kit - Pre-Assembly Test 02: SW-520D Tilt Sensor Test
  ================================================================================
  Purpose:
  - Verify the SW-520D gold-capped ball-bearing tilt sensor before body assembly.
  - Used by Bob Robot for fall detection, tumble alarms, and balance protection.
  - Gives live feedback on the Serial Monitor AND flashes the onboard LED (Pin 13).
  
  Wiring Connection:
  --------------------------------------------------
  SW-520D Sensor Pin     Arduino Nano / Uno Pin
  --------------------------------------------------
  Signal / DO (Leg 1)    D10
  GND (Leg 2)            GND
  VCC (if 3-pin module)  5V (Only if using 3-pin breakout board)
  --------------------------------------------------
  * Note: If using the 2-pin bare gold tilt cylinder:
    - Connect one pin to D8, and the other pin to GND.
    - Arduino's internal pull-up resistor (INPUT_PULLUP) is automatically enabled.
  ================================================================================
*/

const int TILT_PIN   = 10;  // Tilt sensor digital input
const int LED_PIN    = 13; // Onboard Arduino LED for instant visual feedback
const int BUZZER_PIN = 13;  // Optional: Piezo buzzer tone (D13) if connected

int lastTiltState = -1;
unsigned long tiltCount = 0;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50; // 50ms noise debounce

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(TILT_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.println(F("================================================="));
  Serial.println(F("  INXH BOB PRE-ASSEMBLY TEST 02: TILT SENSOR"));
  Serial.println(F("================================================="));
  Serial.println(F("  Pin Connections:"));
  Serial.println(F("    Tilt Signal -> Pin 10"));
  Serial.println(F("    GND         -> GND"));
  Serial.println(F("    Onboard LED -> Pin 13 (Flashes on tilt)"));
  Serial.println(F("================================================="));
  Serial.println(F("  INSTRUCTIONS:"));
  Serial.println(F("  1. Hold the sensor UPRIGHT (leads pointing down)."));
  Serial.println(F("  2. Tilt or turn it UPSIDE DOWN."));
  Serial.println(F("  3. Observe live state changes and tilt counter below."));
  Serial.println(F("=================================================\n"));
}

void loop() {
  int rawState = digitalRead(TILT_PIN);

  // Detect state change with debounce
  if (rawState != lastTiltState && (millis() - lastDebounceTime > debounceDelay)) {
    lastDebounceTime = millis();
    lastTiltState = rawState;

    if (rawState == HIGH) {
      // Sensor is tilted or inverted (Circuit OPEN)
      tiltCount++;
      digitalWrite(LED_PIN, HIGH);
      tone(BUZZER_PIN, 1000, 80); // Short chirp on tilt

      Serial.print(F("[ALERT] State: TILTED / FALLEN (HIGH) | Event Count: "));
      Serial.print(tiltCount);
      Serial.println(F(" -> Onboard LED is ON"));
    } else {
      // Sensor is upright / standing (Circuit CLOSED)
      digitalWrite(LED_PIN, LOW);

      Serial.print(F("[NORMAL] State: UPRIGHT / STANDING (LOW) | Total Tilts: "));
      Serial.println(tiltCount);
    }
  }

  // Periodic heartbeat every 3 seconds if undisturbed
  static unsigned long lastHeartbeat = 0;
  if (millis() - lastHeartbeat > 3000) {
    lastHeartbeat = millis();
    Serial.print(F("... Status Check: Sensor is currently "));
    Serial.println(digitalRead(TILT_PIN) == HIGH ? F("TILTED") : F("UPRIGHT"));
  }
}
