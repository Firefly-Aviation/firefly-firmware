#include <Arduino.h>
#include "Wire.h"
#include "mpu6050.hpp"
#include "battery.hpp"
#include "pid.hpp"
#include "motor.hpp"
#include "ff-ctl.hpp"
#include "wireless.hpp"


MPU6050 imu;
Battery battery;
PID pid;
MotorController motor;
FFController ffctl;
Wireless wireless;

int8_t batteryVoltage;
int16_t roll, pitch, yaw;
uint8_t inputChannel[4];
bool armed = false;

void setup() {
    delay(1000);

    Serial.begin(115200);
    Serial.println();
    Wire.begin();

    wireless.setup();
    ffctl.setup();

    imu.setup();
    // Validate connection to the IMU
    if (imu.validateConnection()) {
        Serial.print("Connection to ");
        Serial.print(imu.name);
        Serial.println(" validated.");
    } else {
        Serial.print("Connection to ");
        Serial.print(imu.name);
        Serial.println(" failed.");
        exit(1);
    }
    // Callibrate the IMU
    delay(3000);
    Serial.print("Callibrating IMU");
    imu.callibrate();
    Serial.println("Done Callibrating.");

    // Setup the motor controller
    motor.setup();
}

void loop() {
    wireless.loop();
    ffctl.loop(&armed, inputChannel);
    battery.loop();

    imu.read(&roll, &pitch, &yaw);

    pid.input_filter(&roll, &pitch, &yaw);
    pid.calculate_setpoints(inputChannel[0], inputChannel[1], inputChannel[2], inputChannel[3]);
    pid.calculate_pid(&roll, &pitch, &yaw);

    if (armed) {
        motor.set(inputChannel[3], pitch, roll, yaw);
    }
    else {
        motor.set(0,0,0,0);
    }
}
