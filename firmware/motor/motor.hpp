#pragma once

class MotorController {
    private:
        const int motor_1_pin = 14;
        const int motor_2_pin = 12;
        const int motor_3_pin = 15;
        const int motor_4_pin = 13;

        const int frequency = 250;

    public:
        MotorController();
        ~MotorController();

        void setup();
        void set(int throttle, int pid_pitch, int pid_roll, int pid_yaw);
};