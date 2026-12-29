// Smart Cooling Duct — Version 3: SG90 Damper Servo Sweep Test
// Board: ELEGOO Mega 2560 R3
// Wiring: SG90 Orange -> D9, Red -> Ext 5V (+), Brown -> GND (-)
// Damper angles bounded strictly to [0, 90] deg (0 = closed, 90 = fully open)

#include <Servo.h>

constexpr uint8_t SERVO_PIN = 9;
constexpr uint8_t ANGLES[] = {0, 15, 30, 45, 60, 75, 90};
constexpr uint8_t NUM_ANGLES = sizeof(ANGLES) / sizeof(ANGLES[0]);
constexpr unsigned long STEP_HOLD_MS = 1000;

Servo damperServo;

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) {}
  damperServo.attach(SERVO_PIN);
  damperServo.write(0);
  Serial.println(F("# Smart Cooling Duct — SG90 Damper Sweep Test (0-90 deg)"));
  Serial.println(F("timestamp_ms,damper_deg"));
  delay(1000);
}

void loop() {
  // Forward sweep: 0 -> 90 deg (Closed -> Open)
  for (uint8_t i = 0; i < NUM_ANGLES; i++) {
    uint8_t angle = ANGLES[i];
    damperServo.write(angle);
    Serial.print(millis());
    Serial.print(',');
    Serial.println(angle);
    delay(STEP_HOLD_MS);
  }

  // Reverse sweep: 90 -> 0 deg (Open -> Closed)
  for (int i = NUM_ANGLES - 2; i >= 1; i--) {
    uint8_t angle = ANGLES[i];
    damperServo.write(angle);
    Serial.print(millis());
    Serial.print(',');
    Serial.println(angle);
    delay(STEP_HOLD_MS);
  }
}
