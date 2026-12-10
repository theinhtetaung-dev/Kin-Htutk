#include <Wire.h>
#include <SoftwareSerial.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

SoftwareSerial BTSerial(2, 3); // RX=2, TX=3
Adafruit_MPU6050 mpu;

void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600);
  
  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");
    while (1) { delay(10); }
  }
  
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  delay(100);
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  
  float x = a.acceleration.x;
  float y = a.acceleration.y;
  
  char command = 'S';
  int motorSpeed = 0;

  // Y-axis ဖြင့် ရှေ့နှင့်နောက်သို့ သွားခြင်းကို ထိန်းချုပ်ခြင်း
  if (y > 2.0) {
    command = 'F';
    motorSpeed = map((int)(y * 10), 20, 100, 0, 255);  
  } 
  else if (y < -2.0) {
    command = 'B';
    motorSpeed = map((int)(abs(y) * 10), 20, 100, 0, 255);
  } 
  // X-axis ဖြင့် ဘယ်နှင့်ညာသို့ ဘေးတိုက် (Strafe) ရွေ့ခြင်းကို ထိန်းချုပ်ခြင်း
  else if (x > 2.0) {
    command = 'R'; // ဘယ်/ညာ ဘေးတိုက်သွားရန်
    motorSpeed = map((int)(x * 10), 20, 100, 0, 255);
  } 
  else if (x < -2.0) {
    command = 'L'; // ဘယ်ဘက်သို့ ဘေးတိုက်သွားရန်
    motorSpeed = map((int)(abs(x) * 10), 20, 100, 0, 255);
  } 
  else {
    command = 'S'; // အလယ်အနေအထားတွင် ရပ်မည်
    motorSpeed = 0;
  }

  motorSpeed = constrain(motorSpeed, 0, 255);

  // Bluetooth မှတဆင့် ပို့ခြင်း
  BTSerial.print(command);
  BTSerial.println(motorSpeed);

  // Serial Monitor တွင် စစ်ဆေးရန်
  Serial.print("Sent: ");
  Serial.print(command);
  Serial.println(motorSpeed);

  delay(100); 
}