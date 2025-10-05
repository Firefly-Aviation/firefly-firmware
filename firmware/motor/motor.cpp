#include <Arduino.h>
#include "motor.hpp"

MotorController::MotorController() {
};

MotorController::~MotorController() {
};

void MotorController::setup() {
    analogWriteFreq(frequency);
    Serial.println("Motor setup complete");
}

void MotorController::set(int throttle, int pid_pitch, int pid_roll, int pid_yaw) {
    // Note the range of frequency is 0-255 for analogWrite

    if (throttle>200) throttle = 200;
    //Calculate duty cycles for the motors
    int motor_1 = throttle - pid_pitch + pid_roll - pid_yaw;
    int motor_2 = throttle + pid_pitch + pid_roll + pid_yaw;
    int motor_3 = throttle + pid_pitch - pid_roll - pid_yaw;
    int motor_4 = throttle - pid_pitch - pid_roll + pid_yaw;

    //Keep the motors running.
    if (motor_1 < 50) motor_1 = 50;                                         
    if (motor_2 < 50) motor_2 = 50;                                         
    if (motor_3 < 50) motor_3 = 50;                                         
    if (motor_4 < 50) motor_4 = 50;                                         

    //Limit the motor pulse to 100%.
    if(motor_1 > 255) motor_1 = 255;                                         
    if(motor_2 > 255) motor_2 = 255;                                         
    if(motor_3 > 255) motor_3 = 255;                                         
    if(motor_4 > 255) motor_4 = 255;

    analogWrite(motor_1_pin, motor_1);
    analogWrite(motor_2_pin, motor_2);
    analogWrite(motor_3_pin, motor_3);
    analogWrite(motor_4_pin, motor_4);
}