#include <Wire.h>
void setup(){Serial.begin(115200);Wire.begin(1,41,100000);Serial.println(F("Upload Test-Camera first. This test checks the separate external I2C bus without movement."));}
void loop(){for(uint8_t a: {0x08,0x09}){Wire.beginTransmission(a);Serial.print(F("Address 0x"));Serial.print(a,HEX);Serial.println(Wire.endTransmission()==0?F(" ONLINE"):F(" OFFLINE"));}delay(1000);}

