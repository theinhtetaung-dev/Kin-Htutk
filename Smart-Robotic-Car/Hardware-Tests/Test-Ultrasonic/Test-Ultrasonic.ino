const int pins[][2] = {{42, 47}, {21, 14}};
void setup() {
  Serial.begin(115200);
  for (auto &p : pins) {
    pinMode(p[0], OUTPUT);
    pinMode(p[1], INPUT);
  }
}
float readCm(int t, int e) {
  digitalWrite(t, HIGH);
  delayMicroseconds(10);
  digitalWrite(t, LOW);
  unsigned long d = pulseIn(e, HIGH, 25000);
  return d ? d * 0.0343 / 2 : -1;
}
void loop() {
  Serial.print(F("Front: "));
  Serial.print(readCm(42, 47));
  delay(70);
  Serial.print(F(" Rear: "));
  Serial.println(readCm(21, 14));
  delay(200);
}
