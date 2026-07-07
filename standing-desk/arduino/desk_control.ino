/*
 * Motorized standing desk control — Arduino Nano + 2x BTS7960
 * Two actuators driven in parallel (no encoders/sync feedback).
 * Hold UP or DOWN to move; release to stop. Built-in limit switches inside
 * the actuators stop the motors mechanically at end of travel; the timeout
 * and interlock below are software backups, not a substitute for them.
 */

// --- Optional feature: BTS7960 current-sense stall detection -------------
// Wire R_IS/L_IS on both drivers to CURRENT_SENSE_PIN1/2 only if you added
// the Hall/current-sense budget line. Leave at 0 if those pins are unwired
// (an unwired analog pin floats and will cause false trips).
#define ENABLE_CURRENT_SENSE 0
#define STALL_THRESHOLD 700      // analogRead units (0-1023), tune by testing
#define STALL_TRIP_MS 150

// --- Pins ------------------------------------------------------------------
const uint8_t PIN_UP = 2;
const uint8_t PIN_DOWN = 3;

const uint8_t PIN_RPWM1 = 5, PIN_LPWM1 = 6, PIN_EN1 = 7;   // driver 1
const uint8_t PIN_RPWM2 = 9, PIN_LPWM2 = 10, PIN_EN2 = 8;  // driver 2

const uint8_t PIN_IS1 = A0;
const uint8_t PIN_IS2 = A1;

const uint8_t PIN_STATUS_LED = 13;

// --- Tuning ------------------------------------------------------------------
const uint8_t DRIVE_PWM = 220;          // 0-255, leave headroom, don't run at 255
const uint16_t DEBOUNCE_MS = 30;
const uint16_t DIRECTION_DEADTIME_MS = 300;  // pause before reversing direction
const uint32_t MAX_RUN_MS = 70000UL;    // ~450mm @ 7mm/s = 64s; 70s hard cap

enum Motion { STOPPED, GOING_UP, GOING_DOWN };
Motion motion = STOPPED;
Motion lastMotion = STOPPED;

uint32_t motionStartedAt = 0;
uint32_t directionBlockedUntil = 0;
bool faulted = false;

// Debounced button state
bool readButton(uint8_t pin) {
  static uint32_t lastChange[14] = {0};
  static bool stableState[14] = {false};
  bool raw = (digitalRead(pin) == LOW); // INPUT_PULLUP: pressed = LOW
  if (raw != stableState[pin]) {
    if (millis() - lastChange[pin] > DEBOUNCE_MS) {
      stableState[pin] = raw;
      lastChange[pin] = millis();
    }
  } else {
    lastChange[pin] = millis();
  }
  return stableState[pin];
}

void driveStop() {
  digitalWrite(PIN_EN1, LOW);
  digitalWrite(PIN_EN2, LOW);
  analogWrite(PIN_RPWM1, 0);
  analogWrite(PIN_LPWM1, 0);
  analogWrite(PIN_RPWM2, 0);
  analogWrite(PIN_LPWM2, 0);
}

void driveUp() {
  digitalWrite(PIN_EN1, HIGH);
  digitalWrite(PIN_EN2, HIGH);
  analogWrite(PIN_LPWM1, 0);
  analogWrite(PIN_LPWM2, 0);
  analogWrite(PIN_RPWM1, DRIVE_PWM);
  analogWrite(PIN_RPWM2, DRIVE_PWM);
}

void driveDown() {
  digitalWrite(PIN_EN1, HIGH);
  digitalWrite(PIN_EN2, HIGH);
  analogWrite(PIN_RPWM1, 0);
  analogWrite(PIN_RPWM2, 0);
  analogWrite(PIN_LPWM1, DRIVE_PWM);
  analogWrite(PIN_LPWM2, DRIVE_PWM);
}

bool stalled() {
#if ENABLE_CURRENT_SENSE
  static uint32_t overCurrentSince = 0;
  int i1 = analogRead(PIN_IS1);
  int i2 = analogRead(PIN_IS2);
  if (i1 > STALL_THRESHOLD || i2 > STALL_THRESHOLD) {
    if (overCurrentSince == 0) overCurrentSince = millis();
    if (millis() - overCurrentSince > STALL_TRIP_MS) return true;
  } else {
    overCurrentSince = 0;
  }
#endif
  return false;
}

void setup() {
  pinMode(PIN_UP, INPUT_PULLUP);
  pinMode(PIN_DOWN, INPUT_PULLUP);

  pinMode(PIN_RPWM1, OUTPUT);
  pinMode(PIN_LPWM1, OUTPUT);
  pinMode(PIN_EN1, OUTPUT);
  pinMode(PIN_RPWM2, OUTPUT);
  pinMode(PIN_LPWM2, OUTPUT);
  pinMode(PIN_EN2, OUTPUT);
  pinMode(PIN_STATUS_LED, OUTPUT);

  driveStop();
  Serial.begin(9600);
}

void loop() {
  bool up = readButton(PIN_UP);
  bool down = readButton(PIN_DOWN);

  // A latched fault requires both buttons released before re-arming.
  if (faulted) {
    driveStop();
    digitalWrite(PIN_STATUS_LED, (millis() / 200) % 2); // fast blink = fault
    if (!up && !down) faulted = false;
    return;
  }

  // Never allow both directions at once.
  Motion requested = STOPPED;
  if (up && !down) requested = GOING_UP;
  else if (down && !up) requested = GOING_DOWN;

  // Small dead time when switching direction to protect gearbox/driver.
  if (requested != STOPPED && requested != lastMotion && lastMotion != STOPPED) {
    directionBlockedUntil = millis() + DIRECTION_DEADTIME_MS;
    lastMotion = STOPPED;
  }
  if (millis() < directionBlockedUntil) {
    requested = STOPPED;
  }

  if (requested != motion) {
    if (requested == STOPPED) {
      driveStop();
    } else {
      motionStartedAt = millis();
    }
    motion = requested;
    if (motion != STOPPED) lastMotion = motion;
  }

  switch (motion) {
    case GOING_UP:
      if (millis() - motionStartedAt > MAX_RUN_MS) {
        faulted = true;
        Serial.println(F("FAULT: max run time exceeded (UP)"));
        break;
      }
      if (stalled()) {
        faulted = true;
        Serial.println(F("FAULT: stall detected (UP)"));
        break;
      }
      driveUp();
      digitalWrite(PIN_STATUS_LED, HIGH);
      break;

    case GOING_DOWN:
      if (millis() - motionStartedAt > MAX_RUN_MS) {
        faulted = true;
        Serial.println(F("FAULT: max run time exceeded (DOWN)"));
        break;
      }
      if (stalled()) {
        faulted = true;
        Serial.println(F("FAULT: stall detected (DOWN)"));
        break;
      }
      driveDown();
      digitalWrite(PIN_STATUS_LED, HIGH);
      break;

    case STOPPED:
    default:
      digitalWrite(PIN_STATUS_LED, LOW);
      break;
  }
}
