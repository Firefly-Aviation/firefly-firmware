#include "pid.hpp"

PID::PID() {
}

PID::~PID() {
}

void PID::input_filter(int16_t *roll_input, int16_t *pitch_input, int16_t *yaw_input) {
    gyro_roll_input = (gyro_roll_input * 0.8) + ((*roll_input / 57.14286) * 0.2);
    gyro_pitch_input = (gyro_pitch_input * 0.8) + ((*pitch_input / 57.14286) * 0.2);
    gyro_yaw_input = (gyro_yaw_input * 0.8) + ((*yaw_input / 57.14286) * 0.2);
}

void PID::calculate_setpoints(int receiver_input_channel_1, int receiver_input_channel_2, int receiver_input_channel_3, int receiver_input_channel_4) {
    // Calculate roll setpoint
    roll_setpoint = 0;
    if (receiver_input_channel_1 > 127) {
        roll_setpoint = (receiver_input_channel_1 - 127) / 3.0;
    } else if (receiver_input_channel_1 < 127) {
        roll_setpoint = (receiver_input_channel_1 - 127) / 3.0;
    }

    // Calculate pitch setpoint
    pitch_setpoint = 0;
    if (receiver_input_channel_2 > 127) {
        pitch_setpoint = (receiver_input_channel_2 - 127) / 3.0;
    } else if (receiver_input_channel_2 < 127) {
        pitch_setpoint = (receiver_input_channel_2 - 127) / 3.0;
    }

    // Calculate yaw setpoint
    yaw_setpoint = 0;
    if (receiver_input_channel_4 > 127) {
        yaw_setpoint = (receiver_input_channel_4 - 127) / 3.0;
    } else if (receiver_input_channel_4 < 127) {
        yaw_setpoint = (receiver_input_channel_4 - 127) / 3.0;
    }
}

void PID::calculate_pid(int16_t *gyro_roll_input, int16_t *gyro_pitch_input, int16_t *gyro_yaw_input) {
    //Roll Calculation
    temp_error = *gyro_roll_input - roll_setpoint;

    i_roll += i_gain_roll * temp_error;
    if (i_roll > max_roll) {
        i_roll = max_roll;
    } else if (i_roll < max_roll * -1) {
        i_roll = max_roll * -1;
    }

    output_roll = p_gain_roll * temp_error + i_roll + d_gain_roll * (temp_error - prev_roll_error);
    if (output_roll > max_roll) {
        output_roll = max_roll;
    } else if (output_roll < max_roll * -1) {
        output_roll = max_roll * -1;
    }
  
    prev_roll_error = temp_error;


    //Pitch calculations
    temp_error = *gyro_pitch_input - pitch_setpoint;

    i_pitch += i_gain_pitch * temp_error;
    if (i_pitch > max_pitch) {
        i_pitch = max_pitch;
    } else if (i_pitch < max_pitch * -1) {
        i_pitch = max_pitch * -1;
    }
  
    output_pitch = p_gain_pitch * temp_error + i_pitch + d_gain_pitch * (temp_error - prev_pitch_error);
    if (output_pitch > max_pitch) {
        output_pitch = max_pitch;
    } else if (output_pitch < max_pitch * -1) {
        output_pitch = max_pitch * -1;
    }
    
    prev_pitch_error = temp_error;


    //Yaw calculations
    temp_error = *gyro_yaw_input - yaw_setpoint;

    i_yaw += i_gain_yaw * temp_error;
    if(i_yaw > max_yaw) {
        i_yaw = max_yaw;
    } else if(i_yaw < max_yaw * -1) {
        i_yaw = max_yaw * -1;
    }
  
    output_yaw = p_gain_yaw * temp_error + i_yaw + d_gain_yaw * (temp_error - prev_yaw_error);
    if(output_yaw > max_yaw) {
        output_yaw = max_yaw;
    } else if(output_yaw < max_yaw * -1) {
        output_yaw = max_yaw * -1;
    }
    
    prev_yaw_error = temp_error;

    *gyro_roll_input = output_roll;
    *gyro_pitch_input = output_pitch;
    *gyro_yaw_input = output_yaw;
};