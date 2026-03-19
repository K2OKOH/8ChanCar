
#include <Arduino.h>
#include <MotorDriver.h>

MotorDriver motorDriver = MotorDriver(YF_IIC_RZ);

const int offsetM1 = 1;
const int offsetM2 = 1;
const int offsetM3 = 1;
const int offsetM4 = 1;

void setup() {
  Serial.begin(9600);
  Serial.println("Motor Drive Serial Control Start!");
  motorDriver.begin();
  motorDriver.motorConfig(offsetM1, offsetM2, offsetM3, offsetM4);
  motorDriver.setPWMFreq(50);
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "M1F") {
      motorDriver.setSingleMotor(M1, 4096);
      Serial.println("M1 Forward");
    } else if (cmd == "M1B") {
      motorDriver.setSingleMotor(M1, -4096);
      Serial.println("M1 Backward");
    } else if (cmd == "M1S") {
      motorDriver.setSingleMotor(M1, 0);
      Serial.println("M1 Stop");
    } else if (cmd == "M2F") {
      motorDriver.setSingleMotor(M2, 4096);
      Serial.println("M2 Forward");
    } else if (cmd == "M2B") {
      motorDriver.setSingleMotor(M2, -4096);
      Serial.println("M2 Backward");
    } else if (cmd == "M2S") {
      motorDriver.setSingleMotor(M2, 0);
      Serial.println("M2 Stop");
    } else if (cmd == "M3F") {
      motorDriver.setSingleMotor(M3, 4096);
      Serial.println("M3 Forward");
    } else if (cmd == "M3B") {
      motorDriver.setSingleMotor(M3, -4096);
      Serial.println("M3 Backward");
    } else if (cmd == "M3S") {
      motorDriver.setSingleMotor(M3, 0);
      Serial.println("M3 Stop");
    } else if (cmd == "M4F") {
      motorDriver.setSingleMotor(M4, 4096);
      Serial.println("M4 Forward");
    } else if (cmd == "M4B") {
      motorDriver.setSingleMotor(M4, -4096);
      Serial.println("M4 Backward");
    } else if (cmd == "M4S") {
      motorDriver.setSingleMotor(M4, 0);
      Serial.println("M4 Stop");
    } else {
      Serial.println("Unknown Command");
    }
  }
}