// === RC Car with 6 motors (3 each side) - smooth car-like steering ===
// Hardware: 2x MDD10A (CH1 used) + 2x MD10C
// FS-i6S Receiver (CH2=Throttle, CH4=Steering)
// Arduino Nano

// --- RC channel input pins ---
#define CH2 A0   // Throttle
#define CH4 A1   // Steering

// --- Motor control pins (shared per side) ---
#define L_DIR 4
#define L_PWM 5   // PWM
#define R_DIR 7
#define R_PWM 6   // PWM

// --- Tuning ---
const int   deadzone        = 8;      // stick neutral tolerance (-100..100 scale)
const int   maxPWM          = 230;    // max motor speed (0..255)
const float steerExpo       = 0.4;    // 0 = linear, 1 = very soft near center
const float steerAtSpeed    = 0.6;    // steering authority left at full throttle (0.3..1.0)
const int   accelStep       = 4;      // ramp per loop when speeding up (bigger = snappier)
const int   brakeStep       = 8;      // ramp per loop when slowing down
const unsigned long LOOP_MS     = 20; // control loop period
const unsigned long FAILSAFE_MS = 500;
const unsigned long PRINT_MS    = 250;

// --- State ---
int rawCh2 = 1500, rawCh4 = 1500;
unsigned long lastSignalTime = 0, lastLoop = 0, lastPrint = 0;
int curL = 0, curR = 0;   // smoothed outputs, -100..100

// --- Read one RC channel -> -100..100 (1500us = 0). Returns false if invalid ---
bool readChannel(int pin, int &rawOut, int &val) {
  int us = pulseIn(pin, HIGH, 25000);
  rawOut = us;
  if (us < 900 || us > 2100) { val = 0; return false; }
  val = constrain((long)(us - 1500) * 100 / 500, -100, 100);
  return true;
}

// --- Deadzone with rescale, so output still reaches +/-100 ---
int applyDeadzone(int v) {
  if (abs(v) < deadzone) return 0;
  int s = (v > 0) ? 1 : -1;
  return s * (abs(v) - deadzone) * 100 / (100 - deadzone);
}

// --- Expo curve: gentle near center, full at ends ---
int applyExpo(int v, float e) {
  long v3 = (long)v * v * v / 10000;
  return (int)((1.0 - e) * v + e * v3);
}

// --- Move 'cur' toward 'target' with limited step ---
int ramp(int cur, int target) {
  int step = (abs(target) > abs(cur) && (target * cur >= 0)) ? accelStep : brakeStep;
  if (target > cur) return min(cur + step, target);
  if (target < cur) return max(cur - step, target);
  return cur;
}

void setMotors(int left, int right) {
  digitalWrite(L_DIR, left  >= 0 ? HIGH : LOW);
  analogWrite(L_PWM, map(abs(left),  0, 100, 0, maxPWM));
  digitalWrite(R_DIR, right >= 0 ? HIGH : LOW);
  analogWrite(R_PWM, map(abs(right), 0, 100, 0, maxPWM));
}

void stopMotors() {
  curL = curR = 0;
  analogWrite(L_PWM, 0);
  analogWrite(R_PWM, 0);
}

void setup() {
  Serial.begin(115200);
  pinMode(CH2, INPUT);
  pinMode(CH4, INPUT);
  pinMode(L_DIR, OUTPUT);
  pinMode(L_PWM, OUTPUT);
  pinMode(R_DIR, OUTPUT);
  pinMode(R_PWM, OUTPUT);
  stopMotors();
  delay(1500);
  Serial.println(F("=== RC Car: smooth car-like steering ==="));
}

void loop() {
  if (millis() - lastLoop < LOOP_MS) return;
  lastLoop = millis();

  // 1. Read RC
  int thr, yaw;
  bool ok2 = readChannel(CH2, rawCh2, thr);
  bool ok4 = readChannel(CH4, rawCh4, yaw);
  if (ok2 && ok4) lastSignalTime = millis();

  // 2. Failsafe
  if (millis() - lastSignalTime > FAILSAFE_MS) {
    stopMotors();
    if (millis() - lastPrint > PRINT_MS) {
      lastPrint = millis();
      Serial.println(F("!!! FAILSAFE - No RC signal !!!"));
    }
    return;
  }

  // 3. Deadzone + expo
  thr = applyDeadzone(thr);
  yaw = applyDeadzone(yaw);
  yaw = applyExpo(yaw, steerExpo);

  // 4. Reduce steering authority as speed rises (stable, car-like)
  float k = 1.0 - (1.0 - steerAtSpeed) * abs(thr) / 100.0;
  yaw = (int)(yaw * k);

  // 5. Mix, then shift instead of clip so turning still works at full throttle
  int l = thr + yaw;
  int r = thr - yaw;
  if (l >  100) { r -= (l - 100); l =  100; }
  if (l < -100) { r += (-100 - l); l = -100; }
  if (r >  100) { l -= (r - 100); r =  100; }
  if (r < -100) { l += (-100 - r); r = -100; }
  l = constrain(l, -100, 100);
  r = constrain(r, -100, 100);

  // 6. Smooth ramp (no jerks when changing throttle or lane)
  curL = ramp(curL, l);
  curR = ramp(curR, r);

  // 7. Drive
  setMotors(curL, curR);

  // 8. Debug (slow rate so it doesn't disturb timing)
  if (millis() - lastPrint > PRINT_MS) {
    lastPrint = millis();
    Serial.print(F("Thr=")); Serial.print(thr);
    Serial.print(F(" Yaw=")); Serial.print(yaw);
    Serial.print(F(" | L=")); Serial.print(curL);
    Serial.print(F(" R=")); Serial.println(curR);
  }
}
