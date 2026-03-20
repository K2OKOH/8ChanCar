

#include <Arduino.h>
#include <MotorDriver.h>

MotorDriver motorDriver = MotorDriver(YF_IIC_RZ);

const int offsetM1 = 1;
const int offsetM2 = 1;
const int offsetM3 = 1;
const int offsetM4 = 1;

// 轮子一圈约20cm，4096为满速，假设1s可转一圈（可根据实际调整）
const float WHEEL_CIRCLE_CM = 20.0;
const int MAX_SPEED = 4096;

void stopAll() {
  motorDriver.setAllMotor(0);
}

void move(float cm, int speed = MAX_SPEED) {
  // 前进/后退，所有轮同向
  int dir = (cm > 0) ? 1 : -1;
  float t = abs(cm) / WHEEL_CIRCLE_CM; // 1圈20cm，t为圈数
  unsigned long duration = (unsigned long)(t * 1000); // 假设1s一圈
  motorDriver.setMotor(-dir*speed, dir*speed, dir*speed, -dir*speed);
  delay(duration);
  stopAll();
}

void strafe(float cm, int speed = MAX_SPEED) {
  // 左右平移
  int dir = (cm > 0) ? 1 : -1; // 右为正，左为负
  float t = abs(cm) / WHEEL_CIRCLE_CM;
  unsigned long duration = (unsigned long)(t * 1000);
  // 2,3正向，1,4反向
  motorDriver.setMotor(dir*speed, dir*speed, -dir*speed, -dir*speed);
  delay(duration);
  stopAll();
}

void rotate(float deg, int speed = MAX_SPEED) {
  // 旋转，deg>0顺时针，<0逆时针
  float t = abs(deg) / 360.0; // 旋转一圈=360度
  unsigned long duration = (unsigned long)(t * 1000); // 假设1s原地转一圈
  // 1,3正向，2,4反向
  int dir = (deg > 0) ? 1 : -1;
  motorDriver.setMotor(dir*speed, dir*speed, dir*speed, dir*speed);
  delay(duration);
  stopAll();
}

void setup() {
  Serial.begin(9600);
  Serial.println("Mecanum Car Motion Test Ready!");
  motorDriver.begin();
  motorDriver.motorConfig(offsetM1, offsetM2, offsetM3, offsetM4);
  motorDriver.setPWMFreq(50);
}

void loop() {
  static String inputBuffer = "";
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      inputBuffer.trim();
      if (inputBuffer.length() > 0) {
        char type[8] = {0};
        int param = 0;
        int n = sscanf(inputBuffer.c_str(), "%7[^,],%d", type, &param);
        if (n == 2) {
          if (strcmp(type, "F") == 0) {
            move(param, MAX_SPEED);
            Serial.print("Forward done, param="); Serial.println(param, DEC);
          } else if (strcmp(type, "B") == 0) {
            move(-param, MAX_SPEED);
            Serial.print("Backward done, param="); Serial.println(param, DEC);
          } else if (strcmp(type, "L") == 0) {
            strafe(-param, MAX_SPEED);
            Serial.print("Left done, param="); Serial.println(param, DEC);
          } else if (strcmp(type, "R") == 0) {
            strafe(param, MAX_SPEED);
            Serial.print("Right done, param="); Serial.println(param, DEC);
          } else if (strcmp(type, "CW") == 0) {
            rotate(param, MAX_SPEED);
            Serial.print("CW done, param="); Serial.println(param, DEC);
          } else if (strcmp(type, "CCW") == 0) {
            rotate(-param, MAX_SPEED);
            Serial.print("CCW done, param="); Serial.println(param, DEC);
          } else {
            Serial.println("Unknown Command");
          }
        } else {
          Serial.println("Format: F,cm | B,cm | L,cm | R,cm | CW,deg | CCW,deg");
        }
      }
      inputBuffer = "";
    } else {
      inputBuffer += c;
    }
  }
}