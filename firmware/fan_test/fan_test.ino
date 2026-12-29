// Smart Cooling Duct — Version 2: L293D DC Motor / Fan PWM Step Test
// Board: ELEGOO Mega 2560 R3
// Wiring (L293D notch LEFT/UP):
//   Pin 1 (EN1,2) -> D5 (PWM speed)
//   Pin 2 (1A)    -> D6 (HIGH = forward)
//   Pin 7 (2A)    -> D7 (LOW  = forward)
//   Pin 3 & 6     -> DC motor leads
//   Pin 8 (VCC2)  -> 5V rail (motor power)
//   Pin 16 (VCC1) -> 5V rail (logic power)
//   Pins 4,5,12,13 -> GND rail (common ground)

constexpr uint8_t FAN_EN_PIN  = 5;  // PWM (Timer3 on Mega, unaffected by Servo on D9)
constexpr uint8_t FAN_IN1_PIN = 6;
constexpr uint8_t FAN_IN2_PIN = 7;

constexpr uint8_t DUTY_STEPS_PCT[] = {0, 25, 50, 75, 100};
constexpr uint8_t NUM_STEPS = sizeof(DUTY_STEPS_PCT) / sizeof(DUTY_STEPS_PCT[0]);
constexpr unsigned long STEP_HOLD_MS = 3000;

void setFanPwm(uint8_t pwm) {
  digitalWrite(FAN_IN1_PIN, HIGH);
  digitalWrite(FAN_IN2_PIN, LOW);
  analogWrite(FAN_EN_PIN, pwm);
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) {}

  pinMode(FAN_EN_PIN, OUTPUT);
  pinMode(FAN_IN1_PIN, OUTPUT);
  pinMode(FAN_IN2_PIN, OUTPUT);
  setFanPwm(0);

  Serial.println(F("# Smart Cooling Duct — L293D Fan PWM Step Test"));
  Serial.println(F("# Watch which step first starts the motor spinning reliably."));
  Serial.println(F("timestamp_ms,duty_pct,fan_pwm"));
  delay(1500);
}

void loop() {
  for (uint8_t i = 0; i < NUM_STEPS; i++) {
    uint8_t pct = DUTY_STEPS_PCT[i];
    uint8_t pwm = static_cast<uint8_t>((pct * 255UL) / 100UL);
    setFanPwm(pwm);

    Serial.print(millis());
    Serial.print(',');
    Serial.print(pct);
    Serial.print(',');
    Serial.println(pwm);

    delay(STEP_HOLD_MS);
  }
}
