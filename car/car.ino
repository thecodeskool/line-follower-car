// Line-following car that drives around obstacles. Board: Arduino Uno.
// Power: USB power bank -> Arduino, 4 AA box -> motors only.
// Run test_parts first and copy your numbers into SETTINGS below.
#include <Servo.h>

// ---------- SETTINGS (tune these) ----------
const int   BLACK         = LOW;  // what a line sensor reads over black tape
const int   BASE_SPEED    = 255;  // 0-255. Full power: 175 could not move the car on the floor
const float KP            = 40;   // steering strength. Misses curves? try 55
const float KD            = 120;  // straightens up early, before the middle. Still swings? try 160
const float SMOOTH_MS     = 200;  // how far back KD compares with
const unsigned long SEARCH_MS = 1600;  // how long it turns to look for the tape. Misses sharp bends? try 2000
const int   STOP_CM       = 30;   // an obstacle closer than this starts the detour
const float CM_PER_SEC    = 27;   // measured: 55 cm in 2 s at full power
const int   TURN_RIGHT_MS = 680;  // 90 degrees to the right, measured with turn_check
const int   TURN_LEFT_MS  = 400;  // 90 degrees to the left: 440 gave about 100. Check with turn_check
const int   TURN_SPEED    = 255;  // changed it? measure both turns again
const float LEFT_TRIM = 1.0, RIGHT_TRIM = 1.0;  // drifts right? lower LEFT. Drifts left? lower RIGHT
const int   PUSH_LEFT_MS = 40, PUSH_RIGHT_MS = 55;  // search pushes, out of every 90 ms. Right turns are weaker
const int   PASS_CM       = 36;   // distance it tries to keep while going around. Touches it? raise it
const int   SERVO_CENTER = 90, SERVO_LEFT = 180, SERVO_RIGHT = 0;

// ---------- PINS ----------
const int LINE[5] = {A0, A1, A2, A3, A4};           // left to right
const int ENA = 5, IN1 = 7, IN2 = 8;                // left motor
const int ENB = 6, IN3 = 9, IN4 = 10;               // right motor
const int TRIG = 12, ECHO = 11, SERVO_PIN = 3;

Servo neck;
float lastError = 0, slowError = 0;                // slowError trails behind lastError
unsigned long lastSeen = 0, lastPing = 0, lastFloor = 0, lastStep = 0;
int closeCount = 0;
int lastSide = 1;                                   // side the tape was last on: +1 right, -1 left

// ---------- MOTORS ----------
void motor(int en, int a, int b, int speed) {       // speed: -255..255
  digitalWrite(a, speed > 0);
  digitalWrite(b, speed < 0);
  analogWrite(en, min(abs(speed), 255));
}
void drive(int left, int right) {
  motor(ENA, IN1, IN2, left * LEFT_TRIM);
  motor(ENB, IN3, IN4, right * RIGHT_TRIM);
}
void halt() { drive(0, 0); }
int turnMs(int side) { return side == 1 ? TURN_RIGHT_MS : TURN_LEFT_MS; }
void turn90(int side) {                             // side: +1 = right, -1 = left
  drive(side * TURN_SPEED, -side * TURN_SPEED);
  delay(turnMs(side));
  halt(); delay(150);
}

// ---------- SENSORS ----------
int distanceCm() {                                  // 200 = nothing near
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 8000);
  return us == 0 ? 200 : us / 58;
}
void look(int angle) { neck.write(angle); delay(400); }

bool readLine(float &error) {                       // error: -2 (line far left) .. +2
  int sum = 0, n = 0;
  for (int i = 0; i < 5; i++)
    if (digitalRead(LINE[i]) == BLACK) { sum += i - 2; n++; }
  if (n == 0) return false;
  error = (float)sum / n;
  return true;
}

bool allBlack() {                                   // lifted, or past a table edge
  for (int p : LINE) if (digitalRead(p) != BLACK) return false;
  return true;
}

// ---------- SEARCH ----------
// Turn in short pushes, so the car does not swing past the tape. side: +1 right, -1 left
void searchTurn(int side) {
  static unsigned long began = 0, last = 0;
  static int lastDir = 0;
  if (side != lastDir || millis() - last > 200) began = millis();  // a new search
  lastDir = side;
  last = millis();
  // The pushes get longer while it searches, so a weak battery cannot leave it stuck.
  unsigned long push = (side == 1 ? PUSH_RIGHT_MS : PUSH_LEFT_MS) + (millis() - began) / 50;
  if (millis() % 90 < min(push, 85UL)) drive(side * TURN_SPEED, -side * TURN_SPEED);
  else halt();
}

// Turn slowly until a middle eye sees the tape.
bool turnToTape(int side, unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    if (digitalRead(LINE[1]) == BLACK || digitalRead(LINE[2]) == BLACK || digitalRead(LINE[3]) == BLACK) {
      halt();
      return true;
    }
    searchTurn(side);
  }
  halt();
  return false;
}

// ---------- DETOUR ----------
// Drive around the obstacle with the head facing it: far away = steer towards it,
// close = steer away. This also corrects the car's own drift. Stops at the tape behind it.
bool circleToTape(int side) {
  unsigned long start = millis(), lastLook = 0, lastFloorSeen = millis();
  float steer = 0, e;                                  // + towards the obstacle, - away from it
  while (millis() - start < 14000) {
    // Black for 25 ms is tape: a tile gap passes faster. The first 1.5 s is the tape it just left.
    if (!readLine(e) || millis() - start < 1500) lastFloorSeen = millis();
    if (millis() - lastFloorSeen > 25) return true;
    if (millis() - lastLook > 45) {
      lastLook = millis();
      int cm = distanceCm();
      steer = cm < 80 ? constrain((cm - PASS_CM) / 25.0, -0.5, 0.45)
                      : 0.4;                           // lost sight of it: curve gently around
    }
    // Steer by stopping one wheel for part of every 120 ms: slow speeds make it stall.
    bool pushNow = millis() % 120 < fabs(steer) * 120;
    bool stopLeft = pushNow && (steer > 0) == (side == 1);
    bool stopRight = pushNow && !stopLeft;
    drive(stopLeft ? 0 : BASE_SPEED, stopRight ? 0 : BASE_SPEED);
  }
  halt();
  return false;
}

void goAround() {
  halt(); delay(150);
  if (distanceCm() < 18) {                             // too close to turn: back up about 10 cm
    drive(-BASE_SPEED, -BASE_SPEED);
    delay(10.0 / CM_PER_SEC * 1000);
    halt(); delay(150);
    turnToTape(1, 1500);                               // backing up swings it left: straighten up
    delay(150);
  }
  look(SERVO_LEFT);  int left  = distanceCm();
  look(SERVO_RIGHT); int right = distanceCm();
  look(SERVO_CENTER);
  if (max(left, right) < 40) { delay(1000); return; }  // boxed in: wait, then try again
  int side = right >= left ? 1 : -1;

  turn90(side);                                        // away from the line
  look(SERVO_CENTER + side * 45);                      // still in the way? then it turned too little
  for (int i = 0; i < 4 && distanceCm() < 50; i++) {
    drive(side * TURN_SPEED, -side * TURN_SPEED);
    delay(turnMs(side) / 5);
    halt(); delay(150);
  }
  look(side == 1 ? SERVO_LEFT : SERVO_RIGHT);          // watch the obstacle
  bool found = circleToTape(side);
  neck.write(SERVO_CENTER);
  if (!found) { lastSeen = lastFloor = millis(); closeCount = 0; return; }

  drive(BASE_SPEED, BASE_SPEED);
  delay(3.0 / CM_PER_SEC * 1000);                      // roll on a little: it also coasts
  halt(); delay(200);
  bool onTape = turnToTape(side, 2600);                // turn slowly until the tape is under the middle
  lastError = slowError = 0; closeCount = 0;
  lastFloor = lastStep = millis();
  lastSeen = onTape ? millis() : millis() - 400;       // missed it: loop() searches the other way
  lastSide = onTape ? side : -side;
}

// ---------- MAIN ----------
void setup() {
  int outs[] = {ENA, IN1, IN2, ENB, IN3, IN4, TRIG};
  for (int p : outs) pinMode(p, OUTPUT);
  for (int p : LINE) pinMode(p, INPUT);
  pinMode(ECHO, INPUT);
  halt();
  neck.attach(SERVO_PIN);
  look(SERVO_CENTER + 45); look(SERVO_CENTER - 45);    // shake the head: it must end up facing forward
  look(SERVO_CENTER);
  delay(2000);                                         // time to put it down
  lastSeen = lastFloor = millis();
}

void loop() {
  if (!allBlack()) lastFloor = millis();
  if (millis() - lastFloor > 100) { halt(); return; }  // no floor: stop until it is back

  if (millis() - lastPing > 60) {
    lastPing = millis();
    closeCount = distanceCm() < STOP_CM ? closeCount + 1 : 0;
    if (closeCount >= 2) { goAround(); return; }       // 2 in a row, so one glitch is ignored
  }

  float error;
  unsigned long lost = millis() - lastSeen;            // time since the tape was last seen
  bool seen = readLine(error);
  // Tape moves across the eyes gradually. A sudden jump is a tile gap: ignore it briefly.
  if (seen && lost < 100 && fabs(error - lastError) > 1.5) seen = false;

  if (seen) {
    lastError = error;
    lastSeen = millis();
    lost = 0;
    if (error <= -0.5) lastSide = -1;
    if (error >=  0.5) lastSide = 1;
  }

  float step = min((millis() - lastStep) / SMOOTH_MS, 1.0);
  lastStep = millis();
  slowError += (lastError - slowError) * step;

  // Tape left at the side is probably a bend: react sooner than for a brief miss.
  unsigned long hold = fabs(lastError) >= 1 ? 200 : 400;
  if (lost < hold) {                                   // on the tape, or missed it only briefly
    float steer = KP * lastError + KD * (lastError - slowError);
    drive(BASE_SPEED + steer, BASE_SPEED - steer);
  } else if (lost < hold + SEARCH_MS) {                // turn to the side where it was last
    searchTurn(lastSide);
  } else if (lost < hold + 3 * SEARCH_MS) {            // then back, and as far the other way
    searchTurn(-lastSide);
  } else {
    halt();                                            // still lost: stop
  }
  delay(10);
}
