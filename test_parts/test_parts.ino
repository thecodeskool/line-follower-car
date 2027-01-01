// Tests one part at a time. Upload, open Serial Monitor at 9600, send a letter:
//   l = line sensors   d = distance   s = servo   m = each motor
//   f = drive forward 2 s (cm travelled / 2 = CM_PER_SEC)
//   t = turn right for TURN_90_MS (change it until the turn is 90 degrees)
// Keep the wheels off the table for m. The AA plug stays out for l, d and s.
// On the floor, on the power bank (no Mac): hold a hand 10 cm in front of the
// distance sensor for about 2 seconds, then step away. After 3 seconds it does f.
// The next hand does t, then f again, and so on.
#include <Servo.h>
int TURN_90_MS = 420;
const int SPEED = 255;  // full power. car.ino still uses its own BASE_SPEED and TURN_SPEED
const float LEFT_TRIM = 1.0, RIGHT_TRIM = 1.0;  // use f: drifts right? lower LEFT. Left? lower RIGHT
const int LINE[5] = {A0, A1, A2, A3, A4};
const int ENA = 5, IN1 = 7, IN2 = 8, ENB = 6, IN3 = 9, IN4 = 10;
const int TRIG = 12, ECHO = 11, SERVO_PIN = 3;
Servo neck;

void motor(int en, int a, int b, int speed) {
  digitalWrite(a, speed > 0); digitalWrite(b, speed < 0);
  analogWrite(en, min(abs(speed), 255));
}
void drive(int l, int r) {
  motor(ENA, IN1, IN2, l * LEFT_TRIM);
  motor(ENB, IN3, IN4, r * RIGHT_TRIM);
}

int distanceCm() {                    // 0 = nothing near
  digitalWrite(TRIG, HIGH); delayMicroseconds(10); digitalWrite(TRIG, LOW);
  return pulseIn(ECHO, HIGH, 30000) / 58;
}
void forwardTest() { delay(3000); drive(SPEED, SPEED); delay(2000); drive(0, 0); }
void turnTest()    { delay(3000); drive(SPEED, -SPEED); delay(TURN_90_MS); drive(0, 0); }

bool usingMac = false, turnNext = false;
int handCount = 0;
void checkHand() {
  int cm = distanceCm();
  handCount = (cm > 1 && cm < 15) ? handCount + 1 : 0;
  delay(100);
  if (handCount < 10) return;
  if (turnNext) turnTest(); else forwardTest();
  turnNext = !turnNext;
  handCount = 0;
}

void setup() {
  Serial.begin(9600);
  int outs[] = {ENA, IN1, IN2, ENB, IN3, IN4, TRIG};
  for (int p : outs) pinMode(p, OUTPUT);
  for (int p : LINE) pinMode(p, INPUT);
  pinMode(ECHO, INPUT);
  drive(0, 0);
  neck.attach(SERVO_PIN); neck.write(90);
  Serial.println("Send l, d, s, m, f or t");
}

void loop() {
  if (!Serial.available()) { if (!usingMac) checkHand(); return; }
  usingMac = true;                    // letters only, until the next reset
  char c = Serial.read();
  if (c == 'l') for (int n = 0; n < 40; n++) {
    for (int p : LINE) { Serial.print(digitalRead(p)); Serial.print(' '); }
    Serial.println(); delay(250);
  }
  if (c == 'd') for (int n = 0; n < 40; n++) {
    Serial.print(distanceCm()); Serial.println(" cm"); delay(250);
  }
  if (c == 's') { neck.write(175); delay(1000); neck.write(5); delay(1000); neck.write(90); }
  if (c == 'm') {
    Serial.println("left forward");  drive(SPEED, 0); delay(1500); drive(0, 0); delay(800);
    Serial.println("right forward"); drive(0, SPEED); delay(1500); drive(0, 0);
  }
  if (c == 'f') forwardTest();
  if (c == 't') turnTest();
}
