// Smart Cooling Duct — Version 1: DHT11 Sensor Test
// Board: ELEGOO Mega 2560 R3
// Wiring: DHT11 S -> D2, middle (+) -> 5V rail, (-) -> GND rail
// Library required: "DHT sensor library" by Adafruit (+ Adafruit Unified Sensor)

#include <DHT.h>

constexpr uint8_t DHT_PIN = 2;
constexpr uint8_t DHT_TYPE = DHT11;
constexpr unsigned long SAMPLE_INTERVAL_MS = 2000;  // DHT11 needs >= 1-2 s between reads

DHT dht(DHT_PIN, DHT_TYPE);
unsigned long lastReadMs = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) {}
  dht.begin();
  Serial.println(F("# Smart Cooling Duct — DHT11 Sensor Test"));
  Serial.println(F("timestamp_ms,temperature_c,humidity_pct"));
}

void loop() {
  unsigned long now = millis();
  if (now - lastReadMs < SAMPLE_INTERVAL_MS) return;
  lastReadMs = now;

  float tempC = dht.readTemperature();
  float humPct = dht.readHumidity();

  if (isnan(tempC) || isnan(humPct)) {
    Serial.println(F("# ERROR: Failed to read from DHT11. Check D2, 5V, GND wiring and DHT library."));
    return;
  }

  Serial.print(now);
  Serial.print(',');
  Serial.print(tempC, 1);
  Serial.print(',');
  Serial.println(humPct, 1);
}
