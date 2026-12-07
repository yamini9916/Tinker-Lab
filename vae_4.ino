// Smart Street Light System
// Features: LDR sensing, gradual dimming, staggered turn-on,
//           auto-calibration, fault detection, status LED

const int LDR_PIN     = A0;
const int LED_PINS[3] = {9, 10, 11};   // street lights (PWM pins)
const int STATUS_LED  = 6;             // green status LED (daytime indicator)

// Starting calibration range. Auto-calibration widens it as needed.
const int DEFAULT_DARK   = 100;
const int DEFAULT_BRIGHT = 700;
const int MARGIN         = 20;          // so LEDs can reach 0% and 100%

// Staggered turn-on: darkness level (0-255) at which each LED starts glowing
const int START_LEVEL[3] = {0, 60, 120};

// Fault detection limits (a healthy divider never reads these extremes)
const int FAULT_LOW         = 5;
const int FAULT_HIGH        = 1018;
const int FAULT_BRIGHTNESS  = 128;      // fail-safe: lights at 50%

int minSeen = DEFAULT_DARK;
int maxSeen = DEFAULT_BRIGHT;
int smoothed = 0;
bool inFault = false;

int readLDR() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {        // average 10 samples
    sum += analogRead(LDR_PIN);
    delay(2);
  }
  return sum / 10;
}

void setStreetLights(int level0, int level1, int level2) {
  analogWrite(LED_PINS[0], level0);
  analogWrite(LED_PINS[1], level1);
  analogWrite(LED_PINS[2], level2);
}

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 3; i++) pinMode(LED_PINS[i], OUTPUT);
  pinMode(STATUS_LED, OUTPUT);
  smoothed = readLDR();
  Serial.println("Smart Street Light started");
}

void loop() {
  int raw = readLDR();

  // ---------- 1. Fault detection ----------
  if (raw <= FAULT_LOW || raw >= FAULT_HIGH) {
    inFault = true;
    setStreetLights(FAULT_BRIGHTNESS, FAULT_BRIGHTNESS, FAULT_BRIGHTNESS);
    digitalWrite(STATUS_LED, !digitalRead(STATUS_LED));  // blink = fault
    Serial.print("FAULT: LDR reading ");
    Serial.print(raw);
    Serial.println(" - check wiring. Fail-safe lights at 50%");
    delay(250);
    return;                            // skip calibration and normal control
  }

  if (inFault) {                       // sensor recovered
    inFault = false;
    smoothed = raw;
    Serial.println("Sensor recovered - normal operation");
  }

  // ---------- 2. Auto-calibration ----------
  if (raw < minSeen) minSeen = raw;    // new darkest reading
  if (raw > maxSeen) maxSeen = raw;    // new brightest reading

  // ---------- 3. Smoothing ----------
  smoothed = (smoothed * 7 + raw * 3) / 10;

  // ---------- 4. Darkness level: 0 = daylight, 255 = full darkness ----------
  int darkness = map(smoothed, minSeen + MARGIN, maxSeen - MARGIN, 255, 0);
  darkness = constrain(darkness, 0, 255);

  // ---------- 5. Staggered dimming ----------
  int level[3];
  for (int i = 0; i < 3; i++) {
    level[i] = map(darkness, START_LEVEL[i], 255, 0, 255);
    level[i] = constrain(level[i], 0, 255);
  }
  setStreetLights(level[0], level[1], level[2]);

  // ---------- 6. Status LED: ON in daytime, OFF at night ----------
  digitalWrite(STATUS_LED, darkness < 50 ? HIGH : LOW);

  // ---------- 7. Serial output ----------
  Serial.print("LDR: ");       Serial.print(smoothed);
  Serial.print(" | Range: ");  Serial.print(minSeen);
  Serial.print("-");           Serial.print(maxSeen);
  Serial.print(" | Dark: ");   Serial.print(darkness);
  Serial.print(" | L1: ");     Serial.print(map(level[0], 0, 255, 0, 100));
  Serial.print("% L2: ");      Serial.print(map(level[1], 0, 255, 0, 100));
  Serial.print("% L3: ");      Serial.print(map(level[2], 0, 255, 0, 100));
  Serial.println("%");

  delay(100);
}
