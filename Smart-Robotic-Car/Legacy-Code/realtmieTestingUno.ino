#include <AFMotor.h>
#include <SoftwareSerial.h>

SoftwareSerial BTSerial(A0, A1); // RX=A0, TX=A1

// မော်တာ ၄ လုံး သတ်မှတ်ခြင်း (1: Front-Left, 2: Front-Right, 3: Rear-Left, 4: Rear-Right)
AF_DCMotor motor1(1);  
AF_DCMotor motor2(2);  
AF_DCMotor motor3(3);  
AF_DCMotor motor4(4); 

void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600);
   
  StopMotors();
  Serial.println("Receiver Ready for Mecanum...");
}

void loop() {
  if (BTSerial.available()) {
    String btData = BTSerial.readStringUntil('\n');  
    btData.trim(); 
     
    if (btData.length() >= 2) {  
      char command = btData.charAt(0); 
      String speedStr = btData.substring(1); 
      int motorSpeed = speedStr.toInt(); 
       
      motor1.setSpeed(motorSpeed); 
      motor2.setSpeed(motorSpeed); 
      motor3.setSpeed(motorSpeed); 
      motor4.setSpeed(motorSpeed); 
       
      Serial.print("Received - Command: "); 
      Serial.print(command); 
      Serial.print(" | Speed: "); 
      Serial.println(motorSpeed);
       
      // Mecanum Wheel လှုပ်ရှားမှုအလိုက် မော်တာများ လည်ပတ်ပုံ
      if (command == 'F') { MoveForward(); }  
      else if (command == 'B') { MoveBackward(); }  
      else if (command == 'L') { StrafeLeft(); }  
      else if (command == 'R') { StrafeRight(); }  
      else if (command == 'S') { StopMotors(); } 
    } 
  } 
}

void MoveForward() { 
  motor1.run(FORWARD); motor2.run(FORWARD); 
  motor3.run(FORWARD); motor4.run(FORWARD); 
} 

void MoveBackward() { 
  motor1.run(BACKWARD); motor2.run(BACKWARD); 
  motor3.run(BACKWARD); motor4.run(BACKWARD); 
} 

void StrafeLeft() { 
  // ဘယ်ဘက်သို့ ဘေးတိုက်ရွေ့ရန် (Mecanum Logic)
  motor1.run(BACKWARD); motor2.run(FORWARD); 
  motor3.run(FORWARD);  motor4.run(BACKWARD);  
} 

void StrafeRight() { 
  // ညာဘက်သို့ ဘေးတိုက်ရွေ့ရန် (Mecanum Logic)
  motor1.run(FORWARD);  motor2.run(BACKWARD); 
  motor3.run(BACKWARD); motor4.run(FORWARD); 
} 

void StopMotors() { 
  motor1.run(RELEASE); motor2.run(RELEASE); 
  motor3.run(RELEASE); motor4.run(RELEASE); 
}