#pragma once

class Battery {
private:
    float voltage = 0;

    float readVoltage();
public:
    Battery();
    ~Battery();
    void loop();
    float getVoltage();
};