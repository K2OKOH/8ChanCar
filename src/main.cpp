#include <Arduino.h>
#include <MotorDriver.h>

// 电机驱动器初始化 (4轮驱动小车)
MotorDriver motorDriver = MotorDriver(YF_4WDMW);

// 电机方向配置
const int offsetM1 = 1;
const int offsetM2 = 1;
const int offsetM3 = 1;
const int offsetM4 = 1;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial.println("Motor Drive Start!");
  
  // 配置电机方向
  motorDriver.motorConfig(offsetM1, offsetM2, offsetM3, offsetM4);
}

void loop() {
  // put your main code here, to run repeatedly:
  static bool hasRun = false;
  
  if (!hasRun) {
    hasRun = true;
    
    // 小车前进，速度为200/255
    Serial.println("小车前进中...");
    motorDriver.setAllMotor(200);
    
    // 前进2秒
    delay(2000);
    
    // 停止
    motorDriver.setAllMotor(0);
    Serial.println("小车停止");
  }
}