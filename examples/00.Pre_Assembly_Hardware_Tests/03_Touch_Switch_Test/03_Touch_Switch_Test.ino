/*
  ================================================================================
  INXH Robotics Bob Kit - Pre-Assembly Test 03: TTP223 Capacitive Touch Test
  ================================================================================
  Purpose:
  - Verify the TTP223 capacitive touch sensor before installing it in Bob's head.
  - Detects light finger touch through 3D-printed plastic or directly on the pad.
  - Measures tap duration, differentiates between "TAP" and "LONG PRESS", and
    provides instant feedback via onboard LED (Pin 13) and buzzer (Pin 6).
  
  Wiring Connection:
  --------------------------------------------------
  TTP223 Touch Module    Arduino Nano / Uno Pin
  --------------------------------------------------
  VCC                    5V (or 3.3V)
  GND                    GND
  I/O / SIG (Signal)     A0
  --------------------------------------------------
  * Visual Indicator: The small red SMD LED on the TTP223 module should light up
    whenever your finger touches the circular copper pad.
  ================================================================================
*/

const int TOUCH_PIN  = A0;  // TTP223 Touch Signal input
const int LED_PIN    = 13; // Onboard Arduino LED for visual confirmation
const int BUZZER_PIN = 13;  // Optional: Piezo buzzer tone (D13)

int lastTouchState = LOW;
unsigned long touchStartTime = 0;
unsigned long touchCounter = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(TOUCH_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.println(F("================================================="));
  Serial.println(F("  INXH BOB PRE-ASSEMBLY TEST 03: TOUCH SWITCH"));
  Serial.println(F("================================================="));
  Serial.println(F("  Pin Connections:"));
  Serial.println(F("    I/O (SIG)   -> Pin A0"));
  Serial.println(F("    VCC         -> 5V"));
  Serial.println(F("    GND         -> GND"));
  Serial.println(F("    Onboard LED -> Pin 13"));
  Serial.println(F("================================================="));
  Serial.println(F("  INSTRUCTIONS:"));
  Serial.println(F("  1. Touch the circular pad with your finger."));
  Serial.println(F("  2. Test a quick TAP vs. a LONG PRESS (hold > 1 second)."));
  Serial.println(F("  3. Check if the red SMD LED on the sensor PCB lights up."));
  Serial.println(F("=================================================\n"));
}

void loop() {
  int currentState = digitalRead(TOUCH_PIN);

  // Finger just touched pad
  if (currentState == HIGH && lastTouchState == LOW) {
    touchStartTime = millis();
    touchCounter++;
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 2000, 50); // High pitch chirp on touch start

    Serial.print(F("[TOUCH DETECTED] Touch #"));
    Serial.print(touchCounter);
    Serial.println(F(" started -> Onboard LED is ON"));
  }

  // Finger released
  else if (currentState == LOW && lastTouchState == HIGH) {
    unsigned long duration = millis() - touchStartTime;
    digitalWrite(LED_PIN, LOW);

    Serial.print(F("[TOUCH RELEASED] Held for: "));
    Serial.print(duration);
    Serial.print(F(" ms | Type: "));

    if (duration > 1000) {
      Serial.println(F(">>> LONG PRESS / PETTING DETECTED! <<<"));
      tone(BUZZER_PIN, 1500, 150);
    } else {
      Serial.println(F("Quick Tap"));
    }
  }

  lastTouchState = currentState;
  delay(10); // 10ms sampling interval
}
