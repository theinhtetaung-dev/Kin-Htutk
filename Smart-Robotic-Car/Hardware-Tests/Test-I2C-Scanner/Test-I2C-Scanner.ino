#include <Wire.h>
void setup(){Serial.begin(115200);Wire.begin(1,41,100000);}
void loop(){Serial.println(F("Scanning"));for(uint8_t a=1;a<127;a++){Wire.beginTransmission(a);if(Wire.endTransmission()==0){Serial.print(F("Found 0x"));Serial.println(a,HEX);}}delay(2000);}

