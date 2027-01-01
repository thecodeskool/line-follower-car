// Measures the 90 degree turns that car.ino uses to drive around obstacles.
// On the floor, on the power bank, DC plug in: hold a hand 10 cm in front of the
// head for 1 second, then step away. After 3 seconds the car makes 4 LEFT turns,
// waits 5 seconds, then makes 4 RIGHT turns.
// Four good turns = one full circle, so it ends up facing the way it started.
// Copy both numbers to car.ino, and upload car.ino again afterwards.
#include <Servo.h>
const int TURN_LEFT_MS  = 400;   // same as in car.ino. Turned too little? raise it. Too far? lower it
const int TURN_RIGHT_MS = 680;   // same as in car.ino
const int TURN_SPEED = 255;   // same as in car.ino
const int ENA = 5, IN1 = 7, IN2 = 8, ENB = 6, IN3 = 9, IN4 = 10;
const int TRIG = 12, ECHO = 11;
Servo neck;
int handCount = 0;

void motor(int en, int a, int b, int speed) {
  digitalWrite(a, speed > 0);
  digitalWrite(b, speed < 0);
  analogWrite(en, abs(speed));
}
void drive(int left, int right) { motor(ENA, IN1, IN2, left); motor(ENB, IN3, IN4, right); }

int distanceCm() {            // 0 = nothing near
  digitalWrite(TRIG, HIGH); delayMicroseconds(10); digitalWrite(TRIG, LOW);
  return pulseIn(ECHO, HIGH, 30000) / 58;
}

void fourTurns(int side) {    // -1 = left, +1 = right
  for (int i = 0; i < 4; i++) {
    drive(side * TURN_SPEED, -side * TURN_SPEED);
    delay(side == 1 ? TURN_RIGHT_MS : TURN_LEFT_MS);
    drive(0, 0);
    delay(1500);              // time to look at each turn
  }
}

void setup() {
  int outs[] = {ENA, IN1, IN2, ENB, IN3, IN4, TRIG};
  for (int p : outs) pinMode(p, OUTPUT);
  pinMode(ECHO, INPUT);
  drive(0, 0);
  neck.attach(3);
  neck.write(90);
  delay(1000);
}

void loop() {
  int cm = distanceCm();
  handCount = (cm > 1 && cm < 15) ? handCount + 1 : 0;
  delay(100);
  if (handCount < 10) return;
  handCount = 0;
  delay(3000);
  fourTurns(-1);
  delay(5000);
  fourTurns(1);
}
