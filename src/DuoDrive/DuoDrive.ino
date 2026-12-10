#include <SoftwareSerial.h>
#include <Servo.h>

// ================= PINS (same hardware as before) =================
#define BT_RX 2
#define BT_TX 3
#define ENA 5
#define IN1 10
#define IN2 11
#define ENB 9
#define IN3 12
#define IN4 13
#define HORN_PIN 4
#define SERVO_PIN 6
#define TRIG_PIN 7
#define ECHO_PIN 8
#define FRONT_LIGHT_PIN A0
#define IR_PIN A1                 // only used if USE_IR_BUMPER is true

SoftwareSerial Bluetooth(BT_RX, BT_TX);
Servo myServo;

// ================= SETTINGS TO TUNE =================

// --- Servo ---
#define SERVO_REVERSED false      // set true if 'T' test shows left/right swapped
#define SERVO_CENTER 90
const int ANGLE_LEFT  = SERVO_REVERSED ? 20 : 160;
const int ANGLE_RIGHT = SERVO_REVERSED ? 160 : 20;
#define SERVO_DETACH_IDLE true

// --- Distances (cm) ---
#define FRONT_STOP_DIST  30       // stop when the front is closer than this
#define FRONT_CLEAR_DIST 50       // front must be at least this free to go straight after a scan
#define SIDE_OPEN_DIST   40       // a side needs at least this much space to turn into it
#define MAX_DIST 200

// If the sonar gets NO echo while driving, treat it as blocked.
// (Soft or angled surfaces often give no echo.)
// Set false if the car keeps stopping in big open areas.
#define NO_ECHO_IS_BLOCKED true

// --- Optional low IR obstacle sensor (FC-51 type) on A1 ---
// Output goes LOW when it sees an object. Catches low objects the sonar misses.
#define USE_IR_BUMPER false

// --- Motor speeds (0-255) ---
// Back to the OLD code values: both wheels at full speed.
// If you ever need a trim, change in tiny steps of 2-3 only.
int LEFT_FWD_SPEED   = 255;
int LEFT_BACK_SPEED  = 255;
int RIGHT_BACK_DUTY  = 255;       // reverse trim for the RIGHT motor (lower it if reverse curves)
int LEFT_CURVE_SPEED = 200;       // left wheel speed when curving left  (G / H)
int RIGHT_CURVE_DUTY = 200;       // right wheel speed when curving right (I / J)
#define KICK_MS 120               // full power at start so motors begin moving

// --- Turning style ---
// true  = PIVOT turn: one wheel drives, the other wheel is held (or creeps)
// false = old SPOT turn: wheels spin in opposite directions
#define PIVOT_TURNS false
// Speed of the inner (support) wheel while pivoting.
// 0 = inner wheel is held still (brake). Try 60-120 if you want it to creep forward.
#define PIVOT_INNER_SPEED 0

// --- Auto mode timing (ms) ---
#define BACK_MS 400               // short reverse
#define TURN_MS 600               // about 90 degrees (same as your old code; tune)
#define TURN_AROUND_MS 1200       // about 180 degrees (tune)
#define SETTLE_MS 300             // ignore sonar just after starting to move

// --- Optional manual-mode safety brake ---
#define MANUAL_SAFETY_BRAKE false
#define MANUAL_BRAKE_DIST 12

// --- Startup beep ---
#define STARTUP_BEEPS 2
#define STARTUP_BEEP_MS 120
#define STARTUP_GAP_MS 120

// --- Bluetooth connected beep (long beep) ---
#define CONNECT_BEEP_MS 2000          // length of the long beep (2000-3000 = 2-3 seconds)
// Best: wire the HC-05 STATE pin to BT_STATE_PIN and set USE_BT_STATE_PIN true.
// If false, the car gives the long beep when the FIRST command arrives after power-on.
#define USE_BT_STATE_PIN false
#define BT_STATE_PIN A3

// ================= STATE =================
bool autoMode = false;

// Motor state
int leftDirNow = 0, rightDirNow = 0;
int leftSpeedNow = 0, rightDutyNow = 0;
unsigned long kickUntil = 0;
#define SOFT_PWM_US 10000UL

// Horn
unsigned long hornOffAt = 0;

// Servo
unsigned long servoMoved = 0;

// Scan
bool scanning = false;
int scanStep = 0;
unsigned long scanT = 0;
int dFront = 0, dLeft = 0, dRight = 0;

// Auto
enum AutoState { A_FORWARD, A_SCAN, A_BACK, A_TURN };
AutoState autoState = A_FORWARD;
unsigned long stateStart = 0, lastCheck = 0, turnMs = 0;
int closeHits = 0;
bool justBacked = false;         // true = we just backed up; next scan checks LEFT and RIGHT only
bool btWasConnected = false;
bool firstRxDone = false;

// ================= STARTUP BEEP =================
void startupBeep() {
  for (int i = 0; i < STARTUP_BEEPS; i++) {
    digitalWrite(HORN_PIN, HIGH);
    delay(STARTUP_BEEP_MS);
    digitalWrite(HORN_PIN, LOW);
    delay(STARTUP_GAP_MS);
  }
}

// ================= SETUP =================
void setup() {
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(HORN_PIN, OUTPUT);
  pinMode(FRONT_LIGHT_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  if (USE_IR_BUMPER) pinMode(IR_PIN, INPUT);
  if (USE_BT_STATE_PIN) pinMode(BT_STATE_PIN, INPUT);

  digitalWrite(HORN_PIN, LOW);
  digitalWrite(FRONT_LIGHT_PIN, LOW);

  Bluetooth.begin(9600);
  Serial.begin(9600);

  stopCar();
  servoGo(SERVO_CENTER);

  Serial.println("DUODRIVE READY");
  Bluetooth.println("DUODRIVE READY");

  startupBeep();
}

// ================= MAIN LOOP =================
void loop() {
  readBluetooth();
  btConnectCheck();

  if (autoMode) {
    automaticDrive();
  } else {
    if (scanning && updateScan()) reportScan();
    manualSafety();
  }

  hornUpdate();
  servoIdleCheck();
  updateMotors();   // must run every loop
}

// ================= BLUETOOTH =================
void readBluetooth() {
  while (Bluetooth.available()) {
    char c = Bluetooth.read();
    if (c == '\n' || c == '\r') continue;
    if (!USE_BT_STATE_PIN && !firstRxDone) {   // first contact = connected
      firstRxDone = true;
      beep(CONNECT_BEEP_MS);
    }
    handleCommand(c);
  }
}

void btConnectCheck() {
  if (!USE_BT_STATE_PIN) return;
  bool connected = (digitalRead(BT_STATE_PIN) == HIGH);
  if (connected && !btWasConnected) {
    beep(CONNECT_BEEP_MS);
    Serial.println("BT CONNECTED");
  }
  btWasConnected = connected;
}

void goManual() {
  autoMode = false;
  scanning = false;
}

void handleCommand(char c) {
  switch (c) {
    case 'F': goManual(); forward(); break;
    case 'B': goManual(); backward(); break;
    case 'L': goManual(); turnLeft(); break;
    case 'R': goManual(); turnRight(); break;
    case 'G': goManual(); forwardLeft(); break;
    case 'I': goManual(); forwardRight(); break;
    case 'H': goManual(); backwardLeft(); break;
    case 'J': goManual(); backwardRight(); break;
    case 'S': goManual(); stopCar(); break;

    case 'W': digitalWrite(FRONT_LIGHT_PIN, HIGH); break;
    case 'w': digitalWrite(FRONT_LIGHT_PIN, LOW); break;
    case 'V': digitalWrite(HORN_PIN, HIGH); break;
    case 'v': digitalWrite(HORN_PIN, LOW); break;

    case 'A':
      autoMode = true;
      scanning = false;
      stopCar();
      servoGo(SERVO_CENTER);
      justBacked = false;
      enterForward();
      Bluetooth.println("AUTO MODE ON");
      break;

    case 'M':
      goManual();
      stopCar();
      servoGo(SERVO_CENTER);
      Bluetooth.println("MANUAL MODE");
      break;

    case '1': servoGo(ANGLE_LEFT); break;
    case '2': servoGo(SERVO_CENTER); break;
    case '3': servoGo(ANGLE_RIGHT); break;

    case 'D': sendDistance(); break;

    case 'T':  // servo/sonar test: put your hand on the LEFT side first
      goManual();
      stopCar();
      startScan();
      break;
  }
}

// ================= MOTORS =================
// dir: 1 = forward, -1 = backward, 0 = free stop, 2 = brake (wheel held still)
void setDir(int lDir, int rDir) {
  digitalWrite(IN1, lDir > 0 || lDir == 2);
  digitalWrite(IN2, lDir < 0 || lDir == 2);
  digitalWrite(IN3, rDir > 0 || rDir == 2);
  digitalWrite(IN4, rDir < 0 || rDir == 2);
}

void drive(int lDir, int lSpeed, int rDir, int rDuty) {
  bool wasStopped = (leftDirNow == 0 && rightDirNow == 0);
  bool reversing = (lDir * leftDirNow < 0) || (rDir * rightDirNow < 0);

  if (reversing) {               // short pause protects the driver
    analogWrite(ENA, 0);
    digitalWrite(ENB, LOW);
    setDir(0, 0);
    delay(60);
  }

  setDir(lDir, rDir);
  leftDirNow = lDir;  rightDirNow = rDir;
  leftSpeedNow = lSpeed;  rightDutyNow = rDuty;

  if (wasStopped || reversing) kickUntil = millis() + KICK_MS;
}

// Left motor uses real PWM (pin 5).
// Right motor (pin 9) can't use PWM with Servo, so this uses software PWM.
void updateMotors() {
  bool kick = millis() < kickUntil;

  if (leftDirNow == 0) analogWrite(ENA, 0);
  else analogWrite(ENA, kick ? 255 : leftSpeedNow);

  if (rightDirNow == 0) {
    digitalWrite(ENB, LOW);
  } else {
    int duty = kick ? 255 : rightDutyNow;
    if (duty >= 255) digitalWrite(ENB, HIGH);
    else if (duty <= 0) digitalWrite(ENB, LOW);
    else digitalWrite(ENB, (micros() % SOFT_PWM_US) < (unsigned long)duty * SOFT_PWM_US / 255);
  }
}

void stopCar() {
  leftDirNow = 0; rightDirNow = 0;
  leftSpeedNow = 0; rightDutyNow = 0;
  kickUntil = 0;
  analogWrite(ENA, 0);
  digitalWrite(ENB, LOW);
  setDir(0, 0);
}

void forward()       { drive( 1, LEFT_FWD_SPEED,   1, 255); }
void backward()      { drive(-1, LEFT_BACK_SPEED, -1, RIGHT_BACK_DUTY); }
void turnLeft() {
  if (PIVOT_TURNS) {
    int d = (PIVOT_INNER_SPEED > 0) ? 1 : 2;
    int v = (PIVOT_INNER_SPEED > 0) ? PIVOT_INNER_SPEED : 255;
    drive(d, v, 1, 255);             // left wheel = support, right wheel drives
  } else {
    drive(-1, 255, 1, 255);
  }
}
void turnRight() {
  if (PIVOT_TURNS) {
    int d = (PIVOT_INNER_SPEED > 0) ? 1 : 2;
    int v = (PIVOT_INNER_SPEED > 0) ? PIVOT_INNER_SPEED : 255;
    drive(1, 255, d, v);             // right wheel = support, left wheel drives
  } else {
    drive(1, 255, -1, 255);
  }
}
void forwardLeft()   { drive( 1, LEFT_CURVE_SPEED,  1, 255); }
void forwardRight()  { drive( 1, LEFT_FWD_SPEED,    1, RIGHT_CURVE_DUTY); }
void backwardLeft()  { drive(-1, LEFT_CURVE_SPEED, -1, RIGHT_BACK_DUTY); }
void backwardRight() { drive(-1, LEFT_BACK_SPEED,  -1, min(RIGHT_CURVE_DUTY, RIGHT_BACK_DUTY)); }

// ================= HORN =================
void beep(unsigned long ms) {
  digitalWrite(HORN_PIN, HIGH);
  hornOffAt = millis() + ms;
}

void hornUpdate() {
  if (hornOffAt && millis() >= hornOffAt) {
    digitalWrite(HORN_PIN, LOW);
    hornOffAt = 0;
  }
}

// ================= SERVO =================
void servoGo(int angle) {
  if (!myServo.attached()) myServo.attach(SERVO_PIN);
  myServo.write(angle);
  servoMoved = millis();
}

void servoIdleCheck() {
  if (SERVO_DETACH_IDLE && myServo.attached() && !scanning &&
      millis() - servoMoved > 800) {
    myServo.detach();
  }
}

// ================= SONAR =================
int pingOnce() {                 // returns cm, 0 = no echo
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long d = pulseIn(ECHO_PIN, HIGH, 12000UL);
  if (d == 0) return 0;
  return (int)(d * 0.0343 / 2);
}

int getDistance() {              // median of 5 readings (used while scanning)
  int r[5];
  for (int i = 0; i < 5; i++) {
    r[i] = pingOnce();
    if (r[i] == 0) r[i] = MAX_DIST;
    delay(8);
  }
  for (int i = 1; i < 5; i++) {  // insertion sort
    int key = r[i];
    int j = i - 1;
    while (j >= 0 && r[j] > key) { r[j + 1] = r[j]; j--; }
    r[j + 1] = key;
  }
  return r[2];
}

void sendDistance() {
  int d = getDistance();
  Bluetooth.print("Distance: "); Bluetooth.print(d); Bluetooth.println(" cm");
  Serial.print("Distance: "); Serial.print(d); Serial.println(" cm");
}

// ================= 3-SIDE SCAN (non-blocking) =================
void startScan() {
  scanning = true;
  scanStep = 0;
  servoGo(SERVO_CENTER);
  scanT = millis();
}

void startScanSides() {          // after backing up: look LEFT and RIGHT only
  scanning = true;
  dFront = 0;
  scanStep = 1;
  servoGo(ANGLE_LEFT);
  scanT = millis();
}

bool updateScan() {              // returns true when the scan is finished
  unsigned long now = millis();
  switch (scanStep) {
    case 0:
      if (now - scanT >= 250) {
        dFront = getDistance();
        servoGo(ANGLE_LEFT); scanT = millis(); scanStep = 1;
      }
      break;
    case 1:
      if (now - scanT >= 400) {
        dLeft = getDistance();
        servoGo(ANGLE_RIGHT); scanT = millis(); scanStep = 2;
      }
      break;
    case 2:
      if (now - scanT >= 550) {
        dRight = getDistance();
        servoGo(SERVO_CENTER); scanT = millis(); scanStep = 3;
      }
      break;
    case 3:
      scanning = false;
      return true;
  }
  return false;
}

void reportScan() {
  Bluetooth.print("Left: ");  Bluetooth.print(dLeft);
  Bluetooth.print(" | Front: "); Bluetooth.print(dFront);
  Bluetooth.print(" | Right: "); Bluetooth.print(dRight);
  Bluetooth.println(" cm");
  Serial.print("Left: "); Serial.print(dLeft);
  Serial.print(" Front: "); Serial.print(dFront);
  Serial.print(" Right: "); Serial.println(dRight);
}

// ================= MANUAL SAFETY BRAKE (optional) =================
void manualSafety() {
  if (!MANUAL_SAFETY_BRAKE) return;
  if (!(leftDirNow > 0 && rightDirNow > 0)) return;
  if (scanning) return;
  if (millis() - lastCheck < 100) return;
  lastCheck = millis();
  int d = pingOnce();
  if (d > 0 && d < MANUAL_BRAKE_DIST) {
    stopCar();
    beep(150);
    Bluetooth.println("BRAKE!");
  }
}

// ================= AUTOMATIC DRIVE =================
void enterForward() {
  forward();
  stateStart = millis();
  lastCheck = millis();
  closeHits = 0;
  autoState = A_FORWARD;
}

void startBack() {
  justBacked = true;
  backward();
  stateStart = millis();
  autoState = A_BACK;
}

void startTurn(bool toLeft, unsigned long ms) {
  turnMs = ms;
  if (toLeft) { Bluetooth.println("TURN LEFT");  turnLeft(); }
  else        { Bluetooth.println("TURN RIGHT"); turnRight(); }
  stateStart = millis();
  autoState = A_TURN;
}

void automaticDrive() {
  unsigned long now = millis();

  switch (autoState) {

    case A_FORWARD:
      if (now - stateStart < SETTLE_MS) break;

      // Low IR sensor (optional) reacts at once
      if (USE_IR_BUMPER && digitalRead(IR_PIN) == LOW) {
        closeHits = 2;
      } else if (now - lastCheck >= 60) {
        lastCheck = now;
        int d = pingOnce();
        if (d == 0) d = NO_ECHO_IS_BLOCKED ? 1 : MAX_DIST;
        closeHits = (d < FRONT_STOP_DIST) ? closeHits + 1 : 0;
      }

      if (closeHits >= 2) {              // confirmed obstacle
        stopCar();
        beep(150);
        Bluetooth.println("OBSTACLE!");
        startScan();
        autoState = A_SCAN;
      }
      break;

    case A_SCAN:
      if (updateScan()) decideAfterScan();
      break;

    case A_BACK:
      if (now - stateStart >= BACK_MS) {
        stopCar();
        startScanSides();                // after backing up: check LEFT and RIGHT only
        autoState = A_SCAN;
      }
      break;

    case A_TURN:
      if (now - stateStart >= turnMs) {
        stopCar();
        enterForward();
      }
      break;
  }
}

void decideAfterScan() {
  reportScan();

  bool goLeft  = (dLeft >= dRight);          // side with more space
  int bestSide = goLeft ? dLeft : dRight;

  // ---- After backing up: only LEFT and RIGHT matter ----
  if (justBacked) {
    justBacked = false;
    if (bestSide >= SIDE_OPEN_DIST) {
      Bluetooth.println("SIDE FREE - TURN");
      startTurn(goLeft, TURN_MS);              // enough space: turn about 90
    } else {
      Bluetooth.println("TURN AROUND");
      startTurn(goLeft, TURN_AROUND_MS);       // no space: turn 180, then go forward
    }
    return;
  }

  // ---- First look: front, left, right ----
  bool frontOpen = (dFront >= FRONT_CLEAR_DIST);
  bool sideOpen  = (bestSide >= SIDE_OPEN_DIST);

  if (frontOpen && dFront >= bestSide) {
    Bluetooth.println("GO FORWARD");
    enterForward();
  } else if (sideOpen) {
    startTurn(goLeft, TURN_MS);
  } else {
    Bluetooth.println("ALL BLOCKED - BACK");   // front, left, right all blocked
    startBack();
  }
}
