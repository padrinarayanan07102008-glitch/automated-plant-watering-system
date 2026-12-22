// Automatic Plant Watering System
// Arduino UNO + Soil Moisture Sensor + Relay Module + DC Water Pump
//
// Assumed hardware configuration (confirm against your actual wiring):
// Soil moisture sensor AO -> Arduino A0
// Relay IN               -> Arduino D7
// Relay VCC/GND          -> 5V/GND (as specified by relay board)
// Pump powered by a separate suitable supply through relay contacts
//
// Many relay modules are ACTIVE-LOW. Set RELAY_ACTIVE_LOW to true for those.
// Calibrate DRY_VALUE and WET_VALUE for your sensor and soil before use.

const int MOISTURE_PIN = A0;
const int RELAY_PIN = 7;

const int DRY_VALUE = 800;  // Example only: sensor reading in dry soil
const int WET_VALUE = 350;  // Example only: sensor reading in wet soil
const int WATERING_THRESHOLD = 35; // Water when estimated moisture is below 35%

const bool RELAY_ACTIVE_LOW = true;
const unsigned long PUMP_ON_TIME_MS = 3000;  // Pump runs for 3 seconds per cycle
const unsigned long SOAK_TIME_MS = 10000;    // Wait for water to spread before next reading
const unsigned long READ_INTERVAL_MS = 2000;

unsigned long lastReadTime = 0;
bool waitingToSoak = false;
unsigned long soakStartTime = 0;

void setPump(bool on) {
  if (RELAY_ACTIVE_LOW) {
    digitalWrite(RELAY_PIN, on ? LOW : HIGH);
  } else {
    digitalWrite(RELAY_PIN, on ? HIGH : LOW);
  }
}

int readMoisturePercent() {
  int raw = analogRead(MOISTURE_PIN);
  // Map calibrated dry-to-wet sensor values to 0-100%.
  int percent = map(raw, DRY_VALUE, WET_VALUE, 0, 100);
  return constrain(percent, 0, 100);
}

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN, OUTPUT);
  setPump(false);
  Serial.println("Automatic Plant Watering System started");
}

void loop() {
  unsigned long now = millis();

  if (waitingToSoak) {
    if (now - soakStartTime >= SOAK_TIME_MS) {
      waitingToSoak = false;
      lastReadTime = now;
    } else {
      return;
    }
  }

  if (now - lastReadTime >= READ_INTERVAL_MS) {
    lastReadTime = now;

    int raw = analogRead(MOISTURE_PIN);
    int moisture = map(raw, DRY_VALUE, WET_VALUE, 0, 100);
    moisture = constrain(moisture, 0, 100);

    Serial.print("Raw sensor value: ");
    Serial.print(raw);
    Serial.print(" | Soil moisture: ");
    Serial.print(moisture);
    Serial.println("%");

    if (moisture < WATERING_THRESHOLD) {
      Serial.println("Soil is dry. Pump ON.");
      setPump(true);
      delay(PUMP_ON_TIME_MS);
      setPump(false);
      Serial.println("Pump OFF. Waiting for water to soak.");
      waitingToSoak = true;
      soakStartTime = millis();
    } else {
      Serial.println("Soil moisture is sufficient. Pump OFF.");
      setPump(false);
    }
  }
}
