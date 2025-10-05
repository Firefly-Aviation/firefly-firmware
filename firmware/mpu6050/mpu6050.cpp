#include <Arduino.h>
#include <Wire.h>
#include "mpu6050.hpp"

#define INVERT_GYRO_YAW

MPU6050::MPU6050() {
}

MPU6050::~MPU6050() {
}

void MPU6050::wakeUp() {
    // Default value for PWR_MGMT_1 (0x6B) is 0x40, which means the gyro is in sleep mode.
    // We need to set it to 0x00 to wake it up.
    // TODO Look into disabling the temperature sensor
    Wire.beginTransmission(address);
    Wire.write(0x6B);
    Wire.write(0x00);
    Wire.endTransmission();
}

void MPU6050::setResolution() {
    // Default value for GYRO_CONFIG (0x1B) is 0x00, which means the gyro is set to 250dps full scale.
    // We need to set it to 0x08 to set the full scale range to 500dps.
    // FS_SEL = GYRO_CONFIG [4:3] 
    // FS_SEL -> Full Scale Range (Sensivity Scale Factor)
    // 00 -> 250dps   (131 LSB/dps)
    // 01 -> 500dps   (65.5 LSB/dps)
    // 10 -> 1000dps  (32.8 LSB/dps)
    // 11 -> 2000dps  (16.4 LSB/dps)
    Wire.beginTransmission(address);
    Wire.write(0x1B);
    Wire.write(0x08);
    Wire.endTransmission();
}
    

bool MPU6050::validateConnection() {
    // Request value of who_am_i register
    Wire.beginTransmission(address);
    Wire.write(who_am_i_register);
    Wire.endTransmission();
    Wire.requestFrom(address, 1);

    // Wait for value recieved or timeout
    uint32_t timeout = millis() + 100;
    while(Wire.available() < 1 && millis() < timeout);

    // Compare to expected who_am_i value
    return Wire.read() == who_am_i_value;
}

void MPU6050::setup() {
    wakeUp();
    setResolution();
}

void MPU6050::read(int16_t *roll, int16_t *pitch, int16_t *yaw) {
    Wire.beginTransmission(address);                                   //Start communication with the gyro.
    Wire.write(0x43);                                                       //Start reading @ register 43h and auto increment with every read.
    Wire.endTransmission();                                                 //End the transmission.
    Wire.requestFrom(address,6);                                      //Request 14 bytes from the gyro.

    while(Wire.available() < 6);                                           //Wait until the 14 bytes are received.
    *pitch = Wire.read()<<8|Wire.read();                              //Read high and low part of the angular data.
    *roll = Wire.read()<<8|Wire.read();                              //Read high and low part of the angular data.
    *yaw = Wire.read()<<8|Wire.read();                              //Read high and low part of the angular data.

    #ifdef INVERT_GYRO_PITCH
    *pitch *= -1;
    #endif

    #ifdef INVERT_GYRO_ROLL
    *roll *= -1;
    #endif

    #ifdef INVERT_GYRO_YAW
    *yaw *= -1;
    #endif 

    *roll -= this->roll_mean;
    *pitch -= this->pitch_mean;
    *yaw -= this->yaw_mean;
}

void MPU6050::callibrate() {
    int16_t roll, pitch, yaw;
    double roll_mean_temp = 0;
    double pitch_mean_temp = 0;
    double yaw_mean_temp = 0;

    int sampleSize = 2000;

    // Let's take multiple gyro data samples so we can determine the average gyro offset (calibration).
    for (int cal_int = 0; cal_int < sampleSize ; cal_int ++){
      if(cal_int % 100 == 0) Serial.print(F("."));
      read(&roll, &pitch, &yaw);
      roll_mean_temp += roll;
      pitch_mean_temp += pitch;
      yaw_mean_temp += yaw;
      delay(3);
    }

    Serial.println();

    roll_mean_temp /= sampleSize;
    pitch_mean_temp /= sampleSize;
    yaw_mean_temp /= sampleSize;

    this->roll_mean = roll_mean_temp;
    this->pitch_mean = pitch_mean_temp;
    this->yaw_mean = yaw_mean_temp;
}

void MPU6050::testOrientation() {
    int16_t roll, pitch, yaw;
    read(&roll, &pitch, &yaw);

    // Serial.print(pitch);
    // Serial.print(" ");
    // Serial.print(roll);
    // Serial.print(" ");
    // Serial.print(yaw);
    // Serial.println(" || ");

    // delay(100);

    // Print gyro data for pitch
    Serial.print("Pitch: ");
    if (pitch >= 0) {
        Serial.print("+");
    }
    Serial.print(pitch/57.14286);

    if (pitch/57.14286 - 2 > 0) {
        Serial.print(" NoU");
    } else if (pitch/57.14286 + 2 < 0) {
        Serial.print(" NoD");
    } else {
        Serial.print(" ---");
    }

    // Print gyro data for roll
    Serial.print(" | Roll: ");
    if (roll >= 0) {
        Serial.print("+");
    }  
    Serial.print(roll/57.14286);

    if (roll/57.14286 - 2 > 0) {
        Serial.print(" RwD");
    } else if (roll/57.14286 + 2 < 0) {
        Serial.print(" RwU");
    } else {
        Serial.print(" ---");
    }

    // Print gyro data for yaw
    Serial.print(" | Yaw: ");
    if (yaw >= 0) {
        Serial.print("+");
    }
    Serial.print(yaw/57.14286);
    
    if (yaw/57.14286 - 2 > 0) {
        Serial.print(" NoR");
    } else if (yaw/57.14286 + 2 < 0) {
        Serial.print(" NoL");
    } else {
        Serial.print(" ---");
    }

    Serial.println();
}