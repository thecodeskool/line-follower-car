// Checks only the line sensor and says what is wrong with each eye.
// Upload, open Serial Monitor at 9600 baud, then send:
//   w = car sitting on plain white    b = car sitting on black
//   a = front lifted in the air, nothing under the sensor
//   v = live signal of all five eyes for 30 seconds, 0 (no volts) to 1023 (5 volts)
// After w, b and a it prints a result for each eye. Send any of them again to redo it.
// Motors and servo stay off. Upload test_parts again afterwards.
const int LINE[5] = {A0, A1, A2, A3, A4};   // eye 1 = car's left
const int MOTOR_PINS[] = {5, 6, 7, 8, 9, 10};
const char PLACES[] = "wba";
char seen[3][5];                            // [white, black, air][eye]
bool done[3] = {false, false, false};

int adc(byte channel) {                     // channel 15 is the chip's own 0 V
  ADMUX = (1 << REFS0) | channel;
  delayMicroseconds(20);
  ADCSRA |= (1 << ADSC);
  while (ADCSRA & (1 << ADSC)) {}
  return ADC;
}

// '0' = black, '1' = white, 'L' = nothing is driving this pin (loose wire)
char readEye(int i) {
  pinMode(LINE[i], INPUT_PULLUP);
  delay(1);
  bool low = digitalRead(LINE[i]) == LOW;   // only a connected wire can hold it low
  pinMode(LINE[i], INPUT);
  if (low) return '0';
  // High: a connected wire stays high. A loose one drains away in small sips.
  int level = 0;
  for (int n = 0; n < 60; n++) { adc(15); level = adc(i); }
  return level > 500 ? '1' : 'L';
}

// Reads one eye 20 times. '?' = it kept changing.
char steadyEye(int i) {
  char first = readEye(i);
  int same = 0;
  for (int n = 0; n < 20; n++) { if (readEye(i) == first) same++; delay(5); }
  return same >= 18 ? first : '?';
}

void printResult(int i) {
  char w = seen[0][i], b = seen[1][i], a = seen[2][i];
  Serial.print("Eye "); Serial.print(i + 1); Serial.print(" (A"); Serial.print(i); Serial.print("): ");
  if (w == 'L' || b == 'L' || a == 'L') Serial.println("LOOSE WIRE. Change its signal wire");
  else if (w == '?' || b == '?' || a == '?') Serial.println("KEEPS CHANGING. Loose wire, or right on the edge");
  else if (w == '1' && b == '0') Serial.println("GOOD");
  else if (w == '1' && b == '1' && a == '0') Serial.println("TOO SENSITIVE. Black looks white");
  else if (w == '1' && b == '1') Serial.println("STUCK ON 1, even in the air");
  else if (w == '0' && b == '0') Serial.println("SEES NO LIGHT. Wire is OK. Eye covered, too high, or bad");
  else Serial.println("ODD. White and black look swapped. Test again");
}

// Raw signal, before anything is turned into 0 or 1.
void liveSignal() {
  for (int i = 0; i < 5; i++) pinMode(LINE[i], INPUT);
  for (int n = 0; n < 100; n++) {
    for (int i = 0; i < 5; i++) {
      long sum = 0;
      for (int k = 0; k < 10; k++) sum += adc(i);
      Serial.print(sum / 10); Serial.print('\t');
    }
    Serial.println();
    delay(300);
  }
  Serial.println("Live view finished");
}

void setup() {
  for (int p : MOTOR_PINS) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  Serial.begin(9600);
  analogRead(A0);                           // switches the voltage reader on
  Serial.println("LINE CHECK. Send w on white, b on black, a in the air, v for live signal");
}

void loop() {
  if (!Serial.available()) return;
  char c = Serial.read();
  if (c == 'v') { liveSignal(); return; }
  const char *place = strchr(PLACES, c);
  if (!place || !*place) return;
  int row = place - PLACES;
  Serial.print(row == 0 ? "White: " : row == 1 ? "Black: " : "Air:   ");
  for (int i = 0; i < 5; i++) {
    seen[row][i] = steadyEye(i);
    Serial.print(seen[row][i]); Serial.print(' ');
  }
  Serial.println();
  done[row] = true;
  if (!(done[0] && done[1] && done[2])) return;
  Serial.println("--- RESULT ---");
  for (int i = 0; i < 5; i++) printResult(i);
}
