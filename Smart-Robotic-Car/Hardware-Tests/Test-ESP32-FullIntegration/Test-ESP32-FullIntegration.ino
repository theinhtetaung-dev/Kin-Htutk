#include <Wire.h>
unsigned long lastBeat=0;void setup(){Serial.begin(115200);Wire.begin(1,41,100000);pinMode(42,OUTPUT);pinMode(47,INPUT);pinMode(21,OUTPUT);pinMode(14,INPUT);Serial.println(F("FULL INTEGRATION MONITOR: actuator movement remains disabled."));}
void loop(){if(millis()-lastBeat<500)return;lastBeat=millis();for(uint8_t a:{0x08,0x09}){Wire.beginTransmission(a);Serial.print(a,HEX);Serial.print(Wire.endTransmission()==0?F(" OK "):F(" FAIL "));}Serial.println(F("No movement commands sent"));}

