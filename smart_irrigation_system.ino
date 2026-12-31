/*
  Smart Irrigation System
  Arduino Uno + analog capacitive soil moisture sensor + single-channel relay.

  Calibrate DRY_RAW and WET_RAW for the actual sensor and potting mix before
  enabling the pump. The relay controls the pump's separate 12 V supply; the
  Arduino does not power the pump.
*/

const byte SENSOR_PIN = A0;
const byte RELAY_PIN = 7;

// Most common Arduino relay modules energize when IN is LOW.
const bool RELAY_ACTIVE_LOW = true;

// Replace these example values after measuring your own dry and moist soil.
// The values can be in either order, but must differ by at least 80 counts.
const int DRY_RAW = 700;
const int WET_RAW = 350;
// Keep false until both readings above have been measured in your actual soil.
const bool CALIBRATION_CONFIRMED = false;

const int START_WATERING_PERCENT = 35;
const int STOP_WATERING_PERCENT = 55;

const unsigned long SAMPLE_INTERVAL_MS = 2000UL;
const unsigned long PUMP_PULSE_MS = 2000UL;
const unsigned long SOAK_TIME_MS = 30000UL;
const unsigned long MAX_PUMP_TIME_PER_CYCLE_MS = 20000UL;
const unsigned long LOCKOUT_TIME_MS = 10UL * 60UL * 1000UL;

enum State : byte {
  MONITORING,
  PUMPING,
  SOAKING,
  LOCKOUT,
  SENSOR_FAULT
};

State state = MONITORING;
unsigned long stateStartedAt = 0;
unsigned long lastSampleAt = 0;
unsigned long pumpTimeThisCycle = 0;
int lastRaw = 0;
int lastMoisturePercent = 0;
bool sensorReadingValid = false;

void setPump(bool on) {
  const byte energizedLevel = RELAY_ACTIVE_LOW ? LOW : HIGH;
  const byte releasedLevel = RELAY_ACTIVE_LOW ? HIGH : LOW;
  digitalWrite(RELAY_PIN, on ? energizedLevel : releasedLevel);
}

int readMedianSensor() {
  const byte count = 9;
  int samples[count];

  for (byte i = 0; i < count; i++) {
    samples[i] = analogRead(SENSOR_PIN);
    delay(8);
  }

  for (byte i = 1; i < count; i++) {
    int value = samples[i];
    int j = i - 1;
    while (j >= 0 && samples[j] > value) {
      samples[j + 1] = samples[j];
      j--;
    }
    samples[j + 1] = value;
  }
  return samples[count / 2];
}

bool updateMoistureReading() {
  lastRaw = readMedianSensor();
  const long span = (long)WET_RAW - (long)DRY_RAW;

  if (!CALIBRATION_CONFIRMED || (span > -80 && span < 80)) {
    sensorReadingValid = false;
    return false;
  }

  // DRY_RAW maps to 0%; WET_RAW maps to 100%, independent of direction.
  long percent = ((long)lastRaw - DRY_RAW) * 100L / span;
  if (percent < 0) percent = 0;
  if (percent > 100) percent = 100;
  lastMoisturePercent = (int)percent;

  // Treat readings pinned near an ADC rail as a likely disconnected or
  // shorted sensor. Verify this behavior against the chosen probe.
  sensorReadingValid = (lastRaw > 3 && lastRaw < 1020);
  return sensorReadingValid;
}

void reportReading() {
  Serial.print(F("Raw: "));
  Serial.print(lastRaw);
  Serial.print(F(" | Moisture: "));
  if (sensorReadingValid) {
    Serial.print(lastMoisturePercent);
    Serial.println(F("%"));
  } else {
    Serial.println(F("invalid; pump off"));
  }
}

void enterState(State nextState) {
  state = nextState;
  stateStartedAt = millis();
}

void setup() {
  // Preload the off level before switching the relay pin to output.
  digitalWrite(RELAY_PIN, RELAY_ACTIVE_LOW ? HIGH : LOW);
  pinMode(RELAY_PIN, OUTPUT);
  setPump(false);

  Serial.begin(115200);
  Serial.println(F("Smart Irrigation System"));
  Serial.println(F("Measure DRY_RAW and WET_RAW, then set CALIBRATION_CONFIRMED to true."));

  if (!updateMoistureReading()) {
    enterState(SENSOR_FAULT);
  }
}

void loop() {
  const unsigned long now = millis();

  if (now - lastSampleAt >= SAMPLE_INTERVAL_MS) {
    lastSampleAt = now;
    const bool valid = updateMoistureReading();
    reportReading();

    if (!valid) {
      setPump(false);
      enterState(SENSOR_FAULT);
    } else if (state == SENSOR_FAULT) {
      Serial.println(F("Sensor reading recovered; monitoring."));
      enterState(MONITORING);
    }
  }

  if (!sensorReadingValid) {
    setPump(false);
    return;
  }

  switch (state) {
    case MONITORING:
      if (lastMoisturePercent <= START_WATERING_PERCENT) {
        pumpTimeThisCycle = 0;
        setPump(true);
        Serial.println(F("Soil is dry; pump pulse started."));
        enterState(PUMPING);
      }
      break;

    case PUMPING:
      if (lastMoisturePercent >= STOP_WATERING_PERCENT) {
        setPump(false);
        Serial.println(F("Stop threshold reached; pump off."));
        enterState(MONITORING);
      } else if (now - stateStartedAt >= PUMP_PULSE_MS) {
        setPump(false);
        pumpTimeThisCycle += PUMP_PULSE_MS;
        if (pumpTimeThisCycle >= MAX_PUMP_TIME_PER_CYCLE_MS) {
          Serial.println(F("Cycle pump limit reached; entering lockout."));
          enterState(LOCKOUT);
        } else {
          Serial.println(F("Pump off; allowing soil to soak."));
          enterState(SOAKING);
        }
      }
      break;

    case SOAKING:
      if (lastMoisturePercent >= STOP_WATERING_PERCENT) {
        Serial.println(F("Target moisture reached."));
        enterState(MONITORING);
      } else if (now - stateStartedAt >= SOAK_TIME_MS) {
        setPump(true);
        Serial.println(F("Soil still dry; next pump pulse started."));
        enterState(PUMPING);
      }
      break;

    case LOCKOUT:
      setPump(false);
      if (now - stateStartedAt >= LOCKOUT_TIME_MS) {
        Serial.println(F("Lockout ended; checking soil again."));
        enterState(MONITORING);
      }
      break;

    case SENSOR_FAULT:
      setPump(false);
      break;
  }
}

