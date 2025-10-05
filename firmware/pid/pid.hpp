#pragma once
#include <Arduino.h>

class PID {
private:
    //PID Settings
    const float p_gain_roll = 1.3;
    const float i_gain_roll = 0.05;
    const float d_gain_roll = 15;
    const int max_roll = 400;

    const float p_gain_pitch = p_gain_roll;
    const float i_gain_pitch = i_gain_roll;
    const float d_gain_pitch = d_gain_roll;
    const int max_pitch = max_roll;

    const float p_gain_yaw = 4.0;
    const float i_gain_yaw = 0.02;
    const float d_gain_yaw = 5;
    const int max_yaw = 400;

    int temp_error;
    int i_roll, prev_roll_error;
    int i_pitch, prev_pitch_error;
    int i_yaw, prev_yaw_error;

public:
    PID();
    ~PID();

    int roll_setpoint, gyro_roll_input;
    int pitch_setpoint, gyro_pitch_input;
    int yaw_setpoint, gyro_yaw_input;

    int output_roll, output_pitch, output_yaw;

    void input_filter(int16_t *roll_input, int16_t *pitch_input, int16_t *yaw_input);
    void calculate_pid(int16_t *pid_roll_input, int16_t *pid_pitch_input, int16_t *gyro_yaw_input);
    void calculate_setpoints(int receiver_input_channel_1, int receiver_input_channel_2, int receiver_input_channel_3, int receiver_input_channel_4);
};