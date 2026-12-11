#pragma once
struct DistanceReading {
  float centimeters;
  bool valid;
  unsigned long measuredAt;
};
class UltrasonicSensors {
public:
  void begin();
  void update();
  DistanceReading front() const { return frontReading; }
  DistanceReading rear() const { return rearReading; }

private:
  DistanceReading frontReading = {0, false, 0}, rearReading = {0, false, 0};
  bool measureFront = true;
  unsigned long lastMeasurementAt = 0;
  DistanceReading measure(int trigger, int echo);
};
