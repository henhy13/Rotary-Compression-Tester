/*Rotary Compression Tester
Inspired by twistedrotors TR-01 DIY Rotary Engine Compression Tester
Refactored by HenHy13 

This code assumes you are using a 200psi 0.5-4.5v pressure transducer. 
If your specs are different you may configure them in variable declaration.
*/

const int SENSOR_PIN = A0;

// Sensor configuration 
//Set this to your transducers pressure rating
const float SENSOR_MAX_PSI = 200.0;

// Sensor output spec
const float ADC_REF_VOLTAGE = 5.0;
const int ADC_MAX_COUNTS = 1023;
const float SENSOR_ZERO_VOLTAGE = 0.5;
const float SENSOR_FULL_VOLTAGE = 4.5;

// Detection tuning
const float START_THRESHOLD_PSI = 20.0;     // Pressure threshold to start a pulse
const float PEAK_DROP_THRESHOLD_PSI = 5.0;  // Peak considered over after dropping this much
const float VALLEY_RISE_THRESHOLD_PSI = 5.0;// Valley considered over after rising this much

// Timing 
const unsigned long WAIT_TIMEOUT_MS = 1500; // Prevent infinite loops
const unsigned long MS_PER_MINUTE = 60000UL;
const int SHAFT_TO_ROTOR_RATIO = 3;         // shaft spins 3x rotor speed

// Output 
bool firstRun = true;

// Read averaged ADC to reduce noise
int readAveragedADC(int pin, int samples = 8) {
  long sum = 0;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(pin);
  }
  return (int)(sum / samples);
}

// Convert ADC reading to sensor voltage
float adcToVoltage(int adc) {
  return adc * (ADC_REF_VOLTAGE / ADC_MAX_COUNTS);
}

// Convert sensor voltage to PSI
float voltageToPSI(float voltage) {
  float psi = ((voltage - SENSOR_ZERO_VOLTAGE) /
               (SENSOR_FULL_VOLTAGE - SENSOR_ZERO_VOLTAGE)) * SENSOR_MAX_PSI;

  if (psi < 0.0) psi = 0.0;
  if (psi > SENSOR_MAX_PSI) psi = SENSOR_MAX_PSI;

  return psi;
}

// Convert sensor values to PSI
float readPressurePSI() {
  int raw = readAveragedADC(SENSOR_PIN, 8);
  float voltage = adcToVoltage(raw);
  return voltageToPSI(voltage);
}

// Wait for pressure to rise above threshold so we know a real pulse is starting
bool waitForPulseStart(float thresholdPsi) {
  unsigned long start = millis();

  while (millis() - start < WAIT_TIMEOUT_MS) {
    float psi = readPressurePSI();
    if (psi >= thresholdPsi) {
      return true;
    }
  }

  return false;
}

// Follow one compression pulse until it peaks and drops off
// Returns true if a peak was found
bool capturePeak(float &peakPsi) {
  unsigned long start = millis();
  peakPsi = 0.0;

  float currentPsi = readPressurePSI();

  while (millis() - start < WAIT_TIMEOUT_MS) {
    currentPsi = readPressurePSI();

    if (currentPsi > peakPsi) {
      peakPsi = currentPsi;
    }

    // Once pressure drops enough below the peak, pulse is over
    if ((peakPsi - currentPsi) > PEAK_DROP_THRESHOLD_PSI) {
      return true;
    }
  }

  return false;
}

// After a peak, wait until pressure bottoms out and rises again,
// indicates the next face is coming
bool waitForNextPulseTransition() {
  unsigned long start = millis();
  float currentPsi = readPressurePSI();
  float minPsi = currentPsi;

  while (millis() - start < WAIT_TIMEOUT_MS) {
    currentPsi = readPressurePSI();

    if (currentPsi < minPsi) {
      minPsi = currentPsi;
    }

    // Once pressure rises enough above the valley, expect the next pulse
    if ((currentPsi - minPsi) > VALLEY_RISE_THRESHOLD_PSI) {
      return true;
    }
  }

  return false;
}

// Capture 3 rotor-face compression peaks
// elapsedMs is the total time taken to capture the 3 pulses
bool measureThreeFaces(float faces[3], unsigned long &elapsedMs) {
  for (int i = 0; i < 3; i++) {
    faces[i] = 0.0;
  }

  // Wait for first real pulse before timing starts
  if (!waitForPulseStart(START_THRESHOLD_PSI)) {
    elapsedMs = 0;
    return false;
  }

  unsigned long startTime = millis();

  for (int i = 0; i < 3; i++) {
    if (!capturePeak(faces[i])) {
      elapsedMs = 0;
      return false;
    }

    // after first and second peak, wait for valley torise transition before trying to capture the next face
    if (i < 2) {
      if (!waitForNextPulseTransition()) {
        elapsedMs = 0;
        return false;
      }
    }
  }

  unsigned long endTime = millis();
  elapsedMs = endTime - startTime;
  return (elapsedMs > 0);
}

// Convert elapsed time for 3 face pulses into eccentric shaft RPM
unsigned long calculateRPM(unsigned long elapsedMs) {
  if (elapsedMs == 0) return 0;
  return (SHAFT_TO_ROTOR_RATIO * MS_PER_MINUTE) / elapsedMs;
}

// Print results
void printResults(const float faces[3], unsigned long rpm) {
  char line[64];

  snprintf(
    line,
    sizeof(line),
    "PSI: %03d %03d %03d   RPM: %03lu",
    (int)(faces[0] + 0.5),
    (int)(faces[1] + 0.5),
    (int)(faces[2] + 0.5),
    rpm
  );

  Serial.println(line);
}

// Optional debug helper
void printSensorDebug() {
  int raw = readAveragedADC(SENSOR_PIN, 8);
  float voltage = adcToVoltage(raw);
  float psi = voltageToPSI(voltage);

  Serial.print("RAW: ");
  Serial.print(raw);
  Serial.print("  V: ");
  Serial.print(voltage, 3);
  Serial.print("  PSI: ");
  Serial.println(psi, 1);
}


// Setup
void setup() {
  Serial.begin(19200);
  delay(500);

  Serial.println("The lord laughs at the wicked");
  Serial.println("For he knows their apex seals will fail");
  Serial.println("Rotary Engine Compression Tester");
  Serial.println("");

  if (firstRun) {
    Serial.println("PSI: 000 000 000   RPM: 000");
    firstRun = false;
  }
}

// Main loop
void loop() {
  float faces[3];
  unsigned long elapsedMs = 0;

  bool ok = measureThreeFaces(faces, elapsedMs);

  if (ok) {
    unsigned long rpm = calculateRPM(elapsedMs);
    printResults(faces, rpm);
  } else {
    Serial.println("ERROR: You need an engine rebuild!! (No 3 face rotor capture)");
  }

  delay(200);
}
