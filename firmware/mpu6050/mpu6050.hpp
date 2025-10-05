#pragma once

class MPU6050 {
private:
    const uint16_t address = 0x68; // Default I2C address for MPU6050
    const uint16_t who_am_i_register = 0x75; // WHO_AM_I register address
    const uint16_t who_am_i_value = 0x68; // Expected value for WHO_AM_I register

    double roll_mean = 0;
    double pitch_mean = 0;
    double yaw_mean = 0;

    void wakeUp();
    void setResolution();
public:
    const char name[8] = "MPU6050";

    MPU6050();
    ~MPU6050();

    bool validateConnection();
    void setup();
    void read(int16_t *roll, int16_t *pitch, int16_t *yaw);
    void callibrate();
    void testOrientation();
};