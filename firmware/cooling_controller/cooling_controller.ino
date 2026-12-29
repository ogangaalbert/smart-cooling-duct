// Smart Cooling Duct — Integrated Adaptive Airflow Controller (Mega 2560)
// Hardware: ELEGOO Mega 2560 R3 + DHT11 (D2) + L293D (D5/D6/D7) + SG90 Servo (D9)
// Library:  "DHT sensor library" by Adafruit (+ Adafruit Unified Sensor)
//
// Operating Modes (Section 9):
//   A = Passive cooling         (fan OFF, damper OPEN 90 deg)
//   B = Constant-speed cooling  (fixed fan PWM, damper OPEN 90 deg)
//   C = Temp-controlled fan     (proportional fan, damper OPEN 90 deg)
//   D = Adaptive airflow        (proportional fan + damper 15-90 deg) [DEFAULT]
//   E = Manual test mode        (user sets FAN and DAMP independently)
//
// Serial Telemetry (115200 baud, every 2000 ms for DHT11 stability):
//   timestamp_ms,temperature_c,humidity_pct,setpoint_c,fan_pwm,damper_deg,mode
//
// Serial Commands (newline-terminated):
//   M:A .. M:E      Set operating mode
//   SP:26.0         Set target temperature (deg C, clamped 15..45)
//   FAN:180         Set manual fan PWM (0..255, used in mode E)
//   CONST:180       Set constant-speed fan PWM (0..255, used in mode B)
//   DAMP:45         Set manual damper angle (0..90 deg, used in mode E)
//   KP:45.0         Set proportional fan gain (PWM per deg C above setpoint)
//   HELP            Print command list

#include <DHT.h>
#include <Servo.h>

// ---- Pin Assignments ----
constexpr uint8_t DHT_PIN     = 2;
constexpr uint8_t DHT_TYPE    = DHT11;
constexpr uint8_t FAN_EN_PIN  = 5;  // PWM
constexpr uint8_t FAN_IN1_PIN = 6;
constexpr uint8_t FAN_IN2_PIN = 7;
constexpr uint8_t SERVO_PIN   = 9;

// ---- Mechanical & Control Limits ----
constexpr uint8_t DAMPER_MIN_DEG      = 0;
constexpr uint8_t DAMPER_MAX_DEG      = 90;
constexpr uint8_t DAMPER_ADAPTIVE_MIN = 15;   // Minimum idle opening in Mode D
constexpr uint8_t MIN_FAN_STARTUP_PWM = 95;   // Tune from fan_test.ino results!
constexpr uint8_t KICK_PWM            = 200;
constexpr unsigned long KICK_MS       = 150;
constexpr float OVERTEMP_LIMIT_C      = 45.0f;
constexpr float HYSTERESIS_BAND_C     = 0.5f;
constexpr unsigned long SAMPLE_MS     = 2000; // DHT11 minimum safe read interval
constexpr unsigned long CONTROL_MS    = 100;  // Non-blocking kick / actuator update
constexpr uint8_t MAX_SENSOR_FAULTS   = 3;

DHT dht(DHT_PIN, DHT_TYPE);
Servo damperServo;

// ---- Runtime State ----
char mode = 'D';
float setpointC = 26.0f;
float kpFan = 50.0f;          // PWM counts per °C above setpoint
uint8_t constFanPwm = 180;
uint8_t manualFanPwm = 0;
uint8_t manualDamperDeg = 90;

float currentTempC = NAN;
float currentHumPct = NAN;
uint8_t currentFanPwm = 0;
uint8_t appliedFanPwm = 0;
uint8_t currentDamperDeg = 90;
uint8_t sensorFaults = 0;

bool kickActive = false;
unsigned long kickEndMs = 0;
unsigned long lastSampleMs = 0;
unsigned long lastControlMs = 0;
String cmdBuffer = "";

void applyFanHardware(uint8_t targetPwm) {
  unsigned long now = millis();
  digitalWrite(FAN_IN1_PIN, HIGH);
  digitalWrite(FAN_IN2_PIN, LOW);

  if (targetPwm == 0) {
    kickActive = false;
    appliedFanPwm = 0;
    analogWrite(FAN_EN_PIN, 0);
    return;
  }

  // Enforce minimum reliable running PWM
  uint8_t bounded = (targetPwm < MIN_FAN_STARTUP_PWM) ? MIN_FAN_STARTUP_PWM : targetPwm;

  // Brief startup kick when transitioning from stopped -> running
  if (appliedFanPwm == 0 && bounded < KICK_PWM && !kickActive) {
    kickActive = true;
    kickEndMs = now + KICK_MS;
    analogWrite(FAN_EN_PIN, KICK_PWM);
    return;
  }

  if (kickActive) {
    if (now < kickEndMs) {
      analogWrite(FAN_EN_PIN, KICK_PWM);
      return;
    }
    kickActive = false;
  }

  appliedFanPwm = bounded;
  analogWrite(FAN_EN_PIN, bounded);
}

void applyDamperHardware(uint8_t deg) {
  uint8_t clamped = constrain(deg, DAMPER_MIN_DEG, DAMPER_MAX_DEG);
  if (clamped != currentDamperDeg) {
    currentDamperDeg = clamped;
    damperServo.write(clamped);
  }
}

void computeControl() {
  // Safety fallback on repeated sensor read failures
  if (sensorFaults >= MAX_SENSOR_FAULTS && mode != 'E') {
    currentFanPwm = 200;
    applyDamperHardware(DAMPER_MAX_DEG);
    return;
  }

  // Overtemperature safety override
  if (!isnan(currentTempC) && currentTempC >= OVERTEMP_LIMIT_C) {
    currentFanPwm = 255;
    applyDamperHardware(DAMPER_MAX_DEG);
    return;
  }

  float errorC = isnan(currentTempC) ? 0.0f : (currentTempC - setpointC);

  switch (mode) {
    case 'A':  // Passive cooling
      currentFanPwm = 0;
      applyDamperHardware(DAMPER_MAX_DEG);
      break;

    case 'B':  // Constant-speed cooling
      currentFanPwm = constFanPwm;
      applyDamperHardware(DAMPER_MAX_DEG);
      break;

    case 'C': {  // Temperature-controlled fan, damper fully open
      if (errorC <= -HYSTERESIS_BAND_C) {
        currentFanPwm = 0;
      } else if (errorC > 0.0f) {
        float cmd = MIN_FAN_STARTUP_PWM + kpFan * errorC;
        currentFanPwm = static_cast<uint8_t>(constrain(static_cast<int>(cmd + 0.5f), 0, 255));
      }
      applyDamperHardware(DAMPER_MAX_DEG);
      break;
    }

    case 'D': {  // Adaptive fan + damper
      if (errorC <= -HYSTERESIS_BAND_C) {
        currentFanPwm = 0;
        applyDamperHardware(DAMPER_ADAPTIVE_MIN);
      } else if (errorC > 0.0f) {
        float cmd = MIN_FAN_STARTUP_PWM + kpFan * errorC;
        currentFanPwm = static_cast<uint8_t>(constrain(static_cast<int>(cmd + 0.5f), 0, 255));
        float damFrac = constrain(errorC / 4.0f, 0.0f, 1.0f);  // Full open at +4 °C error
        uint8_t dAngle = static_cast<uint8_t>(
            DAMPER_ADAPTIVE_MIN + damFrac * (DAMPER_MAX_DEG - DAMPER_ADAPTIVE_MIN) + 0.5f);
        applyDamperHardware(dAngle);
      }
      break;
    }

    case 'E':  // Manual testing
      currentFanPwm = manualFanPwm;
      applyDamperHardware(manualDamperDeg);
      break;

    default:
      mode = 'D';
      break;
  }
}

void printHelp() {
  Serial.println(F("# Commands: M:A..M:E | SP:<C> | FAN:<0-255> | CONST:<0-255> | DAMP:<0-90> | KP:<gain> | HELP"));
}

void handleCommand(String line) {
  line.trim();
  line.toUpperCase();
  if (line.length() == 0) return;

  if (line == "HELP") {
    printHelp();
  } else if (line.startsWith("M:") && line.length() >= 3) {
    char m = line.charAt(2);
    if (m >= 'A' && m <= 'E') {
      mode = m;
      Serial.print(F("# Mode set to "));
      Serial.println(mode);
    }
  } else if (line.startsWith("SP:")) {
    float val = line.substring(3).toFloat();
    setpointC = constrain(val, 15.0f, 45.0f);
    Serial.print(F("# Setpoint set to "));
    Serial.print(setpointC, 1);
    Serial.println(F(" C"));
  } else if (line.startsWith("FAN:")) {
    manualFanPwm = static_cast<uint8_t>(constrain(line.substring(4).toInt(), 0, 255));
    Serial.print(F("# Manual fan PWM = "));
    Serial.println(manualFanPwm);
  } else if (line.startsWith("CONST:")) {
    constFanPwm = static_cast<uint8_t>(constrain(line.substring(6).toInt(), 0, 255));
    Serial.print(F("# Constant fan PWM = "));
    Serial.println(constFanPwm);
  } else if (line.startsWith("DAMP:")) {
    manualDamperDeg = static_cast<uint8_t>(constrain(line.substring(5).toInt(), DAMPER_MIN_DEG, DAMPER_MAX_DEG));
    Serial.print(F("# Manual damper = "));
    Serial.print(manualDamperDeg);
    Serial.println(F(" deg"));
  } else if (line.startsWith("KP:")) {
    float val = line.substring(3).toFloat();
    kpFan = constrain(val, 5.0f, 200.0f);
    Serial.print(F("# Kp set to "));
    Serial.println(kpFan, 1);
  } else {
    Serial.print(F("# Unknown command: "));
    Serial.println(line);
  }
}

void pollSerial() {
  while (Serial.available() > 0) {
    char c = static_cast<char>(Serial.read());
    if (c == '\n' || c == '\r') {
      handleCommand(cmdBuffer);
      cmdBuffer = "";
    } else if (cmdBuffer.length() < 48) {
      cmdBuffer += c;
    }
  }
}

void printTelemetry(unsigned long now) {
  Serial.print(now);
  Serial.print(',');
  if (isnan(currentTempC)) Serial.print(F("NAN"));
  else Serial.print(currentTempC, 1);
  Serial.print(',');
  if (isnan(currentHumPct)) Serial.print(F("NAN"));
  else Serial.print(currentHumPct, 1);
  Serial.print(',');
  Serial.print(setpointC, 1);
  Serial.print(',');
  Serial.print(appliedFanPwm);
  Serial.print(',');
  Serial.print(currentDamperDeg);
  Serial.print(',');
  Serial.println(mode);
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) {}

  pinMode(FAN_EN_PIN, OUTPUT);
  pinMode(FAN_IN1_PIN, OUTPUT);
  pinMode(FAN_IN2_PIN, OUTPUT);
  applyFanHardware(0);

  damperServo.attach(SERVO_PIN);
  damperServo.write(DAMPER_MAX_DEG);
  currentDamperDeg = DAMPER_MAX_DEG;

  dht.begin();

  Serial.println(F("# Smart Cooling Duct — Integrated Controller (Mega 2560)"));
  printHelp();
  Serial.println(F("timestamp_ms,temperature_c,humidity_pct,setpoint_c,fan_pwm,damper_deg,mode"));
}

void loop() {
  pollSerial();
  unsigned long now = millis();

  if (now - lastSampleMs >= SAMPLE_MS) {
    lastSampleMs = now;
    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (isnan(t) || isnan(h)) {
      if (sensorFaults < 255) sensorFaults++;
      Serial.print(F("# WARN: DHT11 read error count="));
      Serial.println(sensorFaults);
    } else {
      sensorFaults = 0;
      currentTempC = t;
      currentHumPct = h;
    }

    computeControl();
    printTelemetry(now);
  }

  if (now - lastControlMs >= CONTROL_MS) {
    lastControlMs = now;
    applyFanHardware(currentFanPwm);
  }
}
