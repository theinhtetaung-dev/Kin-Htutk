#include <AltSoftSerial.h>
#include <ServoTimer2.h>

AltSoftSerial BTSerial;

ServoTimer2 servo11; // X-axis Bottom Servo (0-180)
ServoTimer2 servo10; // X-axis Top Servo (180-360)
ServoTimer2 servo6;  // Y-axis Servo

int xAngle = 0; // Total X Angle (0 to 360)
int yAngle = 0; // Total Y Angle (0 to 180)

int lastS11Angle = -1;
int lastS10Angle = -1;
int lastS6Angle  = -1;

char xCommand = 'S';
char yCommand = 's';

unsigned long lastServoUpdate = 0;
unsigned long lastDataTime = 0;

const unsigned long SERVO_INTERVAL = 15; // 15ms တိုင်း 1 ဒီဂရီ ရွှေ့မည်
const unsigned long TIMEOUT = 200;

// Degree (0-180) ကို Microseconds သို့ ပြောင်းသည့် Function
int angleToMicroseconds(int angle) {
    return map(angle, 0, 180, 750, 2250);
}

void setup()
{
    Serial.begin(9600);
    BTSerial.begin(9600);

    servo11.attach(11);
    servo10.attach(10);
    servo6.attach(6);

    // Initial state: မော်တာ အားလုံး 0 Degree မှ စတင်မည်
    servo11.write(angleToMicroseconds(0));
    servo10.write(angleToMicroseconds(0));
    servo6.write(angleToMicroseconds(0));

    lastS11Angle = 0;
    lastS10Angle = 0;
    lastS6Angle  = 0;
}

void loop()
{
    // 1. Bluetooth Data ဖတ်ယူခြင်း (Pair အဖြစ် ဖတ်မည်)
    while (BTSerial.available() >= 2)
    {
        xCommand = BTSerial.read();
        yCommand = BTSerial.read();
        lastDataTime = millis();
    }

    // 2. Connection Timeout စစ်ဆေးခြင်း
    if (millis() - lastDataTime > TIMEOUT)
    {
        xCommand = 'S';
        yCommand = 's';
    }

    // 3. Servo လှုပ်ရှားမှု ထိန်းချုပ်ခြင်း
    if (millis() - lastServoUpdate >= SERVO_INTERVAL)
    {
        lastServoUpdate = millis();

        // --- X Axis (0 to 360 degrees) ---
        if (xCommand == 'I' && xAngle < 360)
        {
            xAngle++;
        }
        else if (xCommand == 'D' && xAngle > 0)
        {
            xAngle--;
        }

        // --- Y Axis (0 to 180 degrees) ---
        if (yCommand == 'U' && yAngle < 180)
        {
            yAngle++;
        }
        else if (yCommand == 'd' && yAngle > 0)
        {
            yAngle--;
        }

        // X Axis မော်တာနှစ်လုံးအတွက် Angle ခွဲဝေခြင်း
        int target11 = (xAngle > 180) ? 180 : xAngle;
        int target10 = (xAngle > 180) ? (xAngle - 180) : 0;
        int target6  = yAngle;

        // Angle ပြောင်းမှသာ Write ပြုလုပ်မည် (Jitter ကာကွယ်ရန်)
        if (target11 != lastS11Angle)
        {
            servo11.write(angleToMicroseconds(target11));
            lastS11Angle = target11;
        }

        if (target10 != lastS10Angle)
        {
            servo10.write(angleToMicroseconds(target10));
            lastS10Angle = target10;
        }

        if (target6 != lastS6Angle)
        {
            servo6.write(angleToMicroseconds(target6));
            lastS6Angle = target6;
        }
    }
}