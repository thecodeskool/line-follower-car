// Shows which line sensor eye sees the black tape, without a Mac.
// The head points to that eye: far left = eye 1, centre = eye 3, far right = eye 5.
// No tape: the head stays where it was, and the Arduino's small L light is off.
// Wheels stay off. Upload car.ino again afterwards.
#include <Servo.h>
const int LINE[5] = {A0, A1, A2, A3, A4};            // eye 1 = car's left
const int ANGLE[5] = {175, 132, 90, 48, 5};
const int MOTOR_PINS[] = {5, 6, 7, 8, 9, 10};
Servo neck;

void setup() {
  for (int p : MOTOR_PINS) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  for (int p : LINE) pinMode(p, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  neck.attach(3);
  neck.write(90);
  delay(1000);
}

void loop() {
  int sum = 0, n = 0;
  for (int i = 0; i < 5; i++)
    if (digitalRead(LINE[i]) == LOW) { sum += ANGLE[i]; n++; }   // LOW = black
  bool tape = n > 0 && n < 5;                        // all 5 = the car is lifted
  digitalWrite(LED_BUILTIN, tape);
  if (tape) neck.write(sum / n);
  delay(50);
}
