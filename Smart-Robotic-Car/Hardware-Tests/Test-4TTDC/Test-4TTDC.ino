#include <AFMotor.h>
AF_DCMotor motors[] = {AF_DCMotor(1), AF_DCMotor(2), AF_DCMotor(3),
                       AF_DCMotor(4)};
bool enabled = false;
void stopAll() {
  for (auto &m : motors)
    m.run(RELEASE);
}
void setup() {
  Serial.begin(9600);
  stopAll();
  Serial.println(F("Type ENABLE, then F/B/L/R/S. Keep wheels lifted."));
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
  if (!enabled) {
    stopAll();
    return;
  }
  char c = s[0];
  if (!strchr("FBLR", c)) {
    stopAll();
    return;
  }
  for (auto &m : motors)
    m.setSpeed(80);
  int l = c == 'F' || c == 'R' ? FORWARD : BACKWARD;
  int r = c == 'F' || c == 'L' ? FORWARD : BACKWARD;
  motors[0].run(l);
  motors[2].run(l);
  motors[1].run(r);
  motors[3].run(r);
}
