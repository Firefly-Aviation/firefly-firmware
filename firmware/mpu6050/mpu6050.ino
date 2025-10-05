#include "mpu6050.hpp"
#include <Wire.h>

MPU6050 mpu6050;

int16_t roll, pitch, yaw;

void setup() {
    Serial.begin(115200);
    Wire.begin();

    if (!mpu6050.validateConnection()) {
        Serial.println("MPU6050 connection failed");
        while (1);
    }

    mpu6050.setup();
    mpu6050.callibrate();
}

void loop() {
    mpu6050.read(&roll, &pitch, &yaw);
    Serial.print("Roll: ");
    Serial.print(roll/57.14286); // Convert to degrees
    Serial.print(" | Pitch: ");
    Serial.print(pitch/57.14286); // Convert to degrees
    Serial.print(" | Yaw: ");
    Serial.println(yaw/57.14286); // Convert to degrees
    delay(100);
}
