// Checks only the distance sensor. Upload, open Serial Monitor at 9600 baud,
// and hold a flat book about 20 cm in front of the eyes. Prints twice a second.
// Motors and servo stay off. Upload test_parts again afterwards.
const int TRIG = 12, ECHO = 11;
const int MOTOR_PINS[] = {5, 6, 7, 8, 9, 10};

void setup() {
  for (int p : MOTOR_PINS) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  pinMode(TRIG, OUTPUT);
  digitalWrite(TRIG, LOW);
  pinMode(ECHO, INPUT_PULLUP);   // a loose Echo wire then always reads HIGH
  Serial.begin(9600);
  Serial.println("Hold a book 20 cm in front of the sensor");
}

// Waits until Echo is at the wanted level. False if it takes too long.
bool waitFor(int level, unsigned long maxMicros) {
  unsigned long start = micros();
  while (digitalRead(ECHO) != level)
    if (micros() - start > maxMicros) return false;
  return true;
}

void loop() {
  delay(500);
  if (!waitFor(LOW, 300000)) {
    // Pull Echo down for a moment: some copies of the sensor need this to let go.
    pinMode(ECHO, OUTPUT); digitalWrite(ECHO, LOW); delay(10);
    pinMode(ECHO, INPUT_PULLUP); delay(1);
    if (digitalRead(ECHO) == HIGH) {
      Serial.println("STUCK: Echo is always on (loose Echo or Gnd wire, no power, or bad sensor)");
      return;
    }
    Serial.println("Echo was stuck, but it let go. Trying again");
  }
  digitalWrite(TRIG, HIGH); delayMicroseconds(10); digitalWrite(TRIG, LOW);
  if (!waitFor(HIGH, 50000)) {
    Serial.println("NO ANSWER: Echo is connected, but no reply (check Trig and Vcc, or bad sensor)");
    return;
  }
  unsigned long start = micros();
  if (!waitFor(LOW, 300000)) { Serial.println("STUCK: Echo went on and stayed on"); return; }
  unsigned long us = micros() - start;
  if (us > 30000) Serial.println("ANSWERS, but sees nothing. Put the book closer");
  else { Serial.print("WORKING: "); Serial.print(us / 58); Serial.println(" cm"); }
}
