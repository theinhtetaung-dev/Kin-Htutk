float measure(int t, int e) {
  digitalWrite(t, HIGH);
  delayMicroseconds(10);
  digitalWrite(t, LOW);
  unsigned long d = pulseIn(e, HIGH, 25000);
  return d ? d * 0.0343F / 2.0F : -1;
}
void setup() {
  Serial.begin(115200);
  pinMode(42, OUTPUT);
  pinMode(47, INPUT);
  pinMode(21, OUTPUT);
  pinMode(14, INPUT);
  Serial.println(F("Movement is disabled. Verify camera separately, then "
                   "observe both sensors."));
}
void loop() {
  Serial.print(F("Front "));
  Serial.print(measure(42, 47));
  delay(70);
  Serial.print(F(" Rear "));
  Serial.println(measure(21, 14));
  delay(250);
}
