/*
  Shock and Fall Detection System
  Board: Arduino Nano ATmega328P
  Sensor: ADXL335 analog accelerometer

  This portable sketch mirrors the original Proteus prototype while avoiding
  Proteus-only headers. The original sketch remains preserved under
  DETECTION_CHOC_CHUTE/ for simulation compatibility.
*/

#include <Arduino.h>
#include <math.h>

const uint8_t PIN_X = A0;
const uint8_t PIN_Y = A1;
const uint8_t PIN_Z = A2;
const uint8_t PIN_LED = 8;
const uint8_t PIN_BUZZER = 9;

const float V_REF = 5.0F;
const float ZERO_G_VOLTAGE = 1.65F;
const float SENSITIVITY_V_PER_G = 0.330F;

const float FALL_THRESHOLD_G = 0.5F;
const float SHOCK_THRESHOLD_G = 3.0F;

const unsigned long SAMPLE_INTERVAL_MS = 100UL;
const unsigned long ALERT_HOLD_MS = 1500UL;
const int ADC_MAX = 1023;
const int ADC_RAIL_MARGIN = 3;

enum DetectorState {
  STATE_NORMAL,
  STATE_FALL,
  STATE_SHOCK,
  STATE_SENSOR_FAULT
};

struct AccelerationSample {
  int rawX;
  int rawY;
  int rawZ;
  float gX;
  float gY;
  float gZ;
  float totalG;
};

unsigned long lastSampleAt = 0;
unsigned long alertStartedAt = 0;
bool alertActive = false;
DetectorState activeAlertState = STATE_NORMAL;
DetectorState lastReportedState = STATE_SENSOR_FAULT;

float rawToVoltage(const int raw) {
  return (static_cast<float>(raw) * V_REF) / static_cast<float>(ADC_MAX);
}

float voltageToG(const float voltage) {
  return (voltage - ZERO_G_VOLTAGE) / SENSITIVITY_V_PER_G;
}

bool isNearAdcRail(const int raw) {
  return raw <= ADC_RAIL_MARGIN || raw >= (ADC_MAX - ADC_RAIL_MARGIN);
}

AccelerationSample readAcceleration() {
  AccelerationSample sample;
  sample.rawX = analogRead(PIN_X);
  sample.rawY = analogRead(PIN_Y);
  sample.rawZ = analogRead(PIN_Z);

  sample.gX = voltageToG(rawToVoltage(sample.rawX));
  sample.gY = voltageToG(rawToVoltage(sample.rawY));
  sample.gZ = voltageToG(rawToVoltage(sample.rawZ));
  sample.totalG = sqrt(
    (sample.gX * sample.gX) +
    (sample.gY * sample.gY) +
    (sample.gZ * sample.gZ)
  );

  return sample;
}

DetectorState classifySample(const AccelerationSample &sample) {
  if (isNearAdcRail(sample.rawX) || isNearAdcRail(sample.rawY) || isNearAdcRail(sample.rawZ)) {
    return STATE_SENSOR_FAULT;
  }

  if (sample.totalG < FALL_THRESHOLD_G) {
    return STATE_FALL;
  }

  if (sample.totalG > SHOCK_THRESHOLD_G) {
    return STATE_SHOCK;
  }

  return STATE_NORMAL;
}

const char *stateToString(const DetectorState state) {
  switch (state) {
    case STATE_FALL:
      return "fall";
    case STATE_SHOCK:
      return "shock";
    case STATE_SENSOR_FAULT:
      return "sensor_fault";
    case STATE_NORMAL:
    default:
      return "normal";
  }
}

int buzzerFrequencyForState(const DetectorState state) {
  switch (state) {
    case STATE_FALL:
      return 2000;
    case STATE_SHOCK:
      return 500;
    case STATE_SENSOR_FAULT:
      return 1200;
    case STATE_NORMAL:
    default:
      return 0;
  }
}

void setAlarmOutput(const DetectorState state) {
  const int frequency = buzzerFrequencyForState(state);

  if (frequency > 0) {
    digitalWrite(PIN_LED, HIGH);
    tone(PIN_BUZZER, frequency);
    return;
  }

  digitalWrite(PIN_LED, LOW);
  noTone(PIN_BUZZER);
}

void publishDiagnosticEvent(const DetectorState state, const AccelerationSample &sample) {
  Serial.print(F("{\"state\":\""));
  Serial.print(stateToString(state));
  Serial.print(F("\",\"totalG\":"));
  Serial.print(sample.totalG, 3);
  Serial.print(F(",\"x\":"));
  Serial.print(sample.gX, 3);
  Serial.print(F(",\"y\":"));
  Serial.print(sample.gY, 3);
  Serial.print(F(",\"z\":"));
  Serial.print(sample.gZ, 3);
  Serial.println(F("}"));
}

void setup() {
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  Serial.begin(9600);

  digitalWrite(PIN_LED, HIGH);
  delay(500);
  digitalWrite(PIN_LED, LOW);

  Serial.println(F("{\"state\":\"boot\",\"message\":\"system_initialized\"}"));
}

void loop() {
  const unsigned long now = millis();

  if ((now - lastSampleAt) < SAMPLE_INTERVAL_MS) {
    return;
  }

  lastSampleAt = now;
  const AccelerationSample sample = readAcceleration();
  const DetectorState measuredState = classifySample(sample);

  if (measuredState != STATE_NORMAL) {
    alertStartedAt = now;
    alertActive = true;
    activeAlertState = measuredState;
  }

  if (alertActive && (now - alertStartedAt) >= ALERT_HOLD_MS) {
    alertActive = false;
    activeAlertState = STATE_NORMAL;
  }

  const DetectorState outputState = alertActive ? activeAlertState : STATE_NORMAL;
  setAlarmOutput(outputState);

  if (outputState != lastReportedState) {
    publishDiagnosticEvent(outputState, sample);
    lastReportedState = outputState;
  }
}
