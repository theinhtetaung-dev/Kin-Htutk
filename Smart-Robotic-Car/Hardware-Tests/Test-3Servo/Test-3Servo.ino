#include <Servo.h>
Servo servos[3];
bool enabled = false;
void setup() {
  Serial.begin(9600);
  servos[0].attach(9);
  servos[1].attach(10);
  servos[2].attach(11);
  for (auto &s : servos)
    s.write(90);
  Serial.println(F("Type ENABLE, then 1, 2, or 3 for a small move."));
}
void loop() {
  if (!Serial.available())
    return;
  String s = Serial.readStringUntil('\n');
  s.trim();
  if (s == "ENABLE") {
    enabled = true;
    return;
  }
  if (!enabled)
    return;
  int i = s.toInt() - 1;
  if (i >= 0 && i < 3) {
    servos[i].write(100);
    delay(300);
    servos[i].write(90);
  }
}
