#include <Wire.h>
#include <SoftwareSerial.h>

SoftwareSerial BTSerial(2, 3);
const int MPU_ADDR = 0x68;

int16_t AcX, AcY;
long xOffset = 0, yOffset = 0;
float filteredX = 0, filteredY = 0;

const int CALIBRATION_SAMPLES = 100;

// Thresholds
const int MOVE_THRESHOLD = 5000;
const int STOP_THRESHOLD = 3000;

char xCommand = 'S'; // 'I' = Increase, 'D' = Decrease, 'S' = Stop
char yCommand = 's'; // 'U' = Up, 'd' = Down, 's' = Stop

void setup()
{
    Serial.begin(9600);
    Wire.begin();

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x6B);
    Wire.write(0);
    Wire.endTransmission(true);
    delay(500);

    // X နှင့် Y Sensor များ Calibration လုပ်ခြင်း
    long totalX = 0, totalY = 0;
    for (int i = 0; i < CALIBRATION_SAMPLES; i++)
    {
        Wire.beginTransmission(MPU_ADDR);
        Wire.write(0x3B);
        Wire.endTransmission(false);
        Wire.requestFrom(MPU_ADDR, 6, true);

        int16_t tempX = Wire.read() << 8 | Wire.read();
        int16_t tempY = Wire.read() << 8 | Wire.read();
        totalX += tempX;
        totalY += tempY;
        delay(10);
    }
    xOffset = totalX / CALIBRATION_SAMPLES;
    yOffset = totalY / CALIBRATION_SAMPLES;

    BTSerial.begin(9600);
}

void loop()
{
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x3B);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU_ADDR, 6, true);

    AcX = Wire.read() << 8 | Wire.read();
    AcY = Wire.read() << 8 | Wire.read();

    long calibratedX = (long)AcX - xOffset;
    long calibratedY = (long)AcY - yOffset;

    // Low-Pass Filter
    filteredX = (0.7 * filteredX) + (0.3 * calibratedX);
    filteredY = (0.7 * filteredY) + (0.3 * calibratedY);

    // 1. X-Axis Control (360 Degree အတွက်)
    if (filteredX > MOVE_THRESHOLD)
    {
        xCommand = 'I';
    }
    else if (filteredX < -MOVE_THRESHOLD)
    {
        xCommand = 'D';
    }
    else if (abs(filteredX) < STOP_THRESHOLD)
    {
        xCommand = 'S';
    }

    // 2. Y-Axis Control (Pin 6 မော်တာ အတွက်)
    if (filteredY > MOVE_THRESHOLD)
    {
        yCommand = 'U';
    }
    else if (filteredY < -MOVE_THRESHOLD)
    {
        yCommand = 'd';
    }
    else if (abs(filteredY) < STOP_THRESHOLD)
    {
        yCommand = 's';
    }

    // Bluetooth ထို့ Command နှစ်ခုလုံး ပို့မည် (ဥပမာ- "Iu" သို့မဟုတ် "Ss")
    BTSerial.print(xCommand);
    BTSerial.print(yCommand);

    delay(30);
}