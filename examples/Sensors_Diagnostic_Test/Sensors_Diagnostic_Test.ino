/*
  Bob Robot Sensors Comprehensive Diagnostic Test Sketch
  
  Pin Assignments:
  - TTP223 Touch Sensor : Digital Pin 7
  - SW-520D Tilt Sensor  : Digital Pin 8 (Internal Pullup)
  - HC-SR04 Echo Pin    : Digital Pin 9
  - HC-SR04 Trig Pin    : Digital Pin 10
  
  Serial Telemetry:
  - Prints Distance (cm & inches), Touch Sensor state, and Tilt Sensor state
    in real-time to the Serial Monitor at 9600 baud.
*/

#include <Arduino.h>

const int TOUCH_PIN = 7;
const int TILT_PIN  = 8;
const int ECHO_PIN  = 9;
const int TRIG_PIN  = 10;

// Function to measure HC-SR04 Distance in CM
float readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read pulse duration with 30ms (30,000us) timeout (~400cm max range)
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  
  if (duration == 0) {
    return -1.0; // Out of range or sensor disconnected
  }

  // Speed of sound: 343 m/s -> 29.1 us per cm -> 58 us round trip
  float distanceCM = duration / 58.0;
  return distanceCM;
}

void setup() {
  Serial.begin(9600);
  delay(1500);

  Serial.println("=================================================");
  Serial.println("  BOB ROBOT SENSOR DIAGNOSTIC & TELEMETRY TEST");
  Serial.println("=================================================");
  Serial.println("Pins:");
  Serial.println("  - Touch Sensor : Pin 7");
  Serial.println("  - Tilt Sensor  : Pin 8");
  Serial.println("  - Ultrasonic   : Echo Pin 9 | Trig Pin 10");
  Serial.println("=================================================\n");

  pinMode(TOUCH_PIN, INPUT);
  pinMode(TILT_PIN,  INPUT_PULLUP);
  pinMode(TRIG_PIN,  OUTPUT);
  pinMode(ECHO_PIN,  INPUT);

  digitalWrite(TRIG_PIN, LOW);
  delay(500);
}

void loop() {
  // 1. Read Touch Sensor (TTP223)
  bool isTouched = (digitalRead(TOUCH_PIN) == HIGH);

  // 2. Read Tilt Sensor (SW-520D)
  // HIGH indicates tilted / turned upside down
  bool isTilted = (digitalRead(TILT_PIN) == HIGH);

  // 3. Read Ultrasonic Distance (HC-SR04)
  float distanceCM = readDistanceCM();

  // Print Telemetry Dashboard to Serial Monitor
  Serial.print("[TOUCH]: ");
  if (isTouched) {
    Serial.print("TOUCHED  (ACTIVE)  | ");
  } else {
    Serial.print("RELEASED (IDLE)    | ");
  }

  Serial.print("[TILT]: ");
  if (isTilted) {
    Serial.print("TILTED! (FALLEN)  | ");
  } else {
    Serial.print("UPRIGHT (NORMAL)  | ");
  }

  Serial.print("[ULTRASONIC]: ");
  if (distanceCM > 0) {
    Serial.print(distanceCM, 1);
    Serial.print(" cm (");
    Serial.print(distanceCM / 2.54, 1);
    Serial.println(" in)");
  } else {
    Serial.println("OUT OF RANGE / NO ECHO");
  }

  delay(300); // Telemetry update rate: 3.3 Hz
}
