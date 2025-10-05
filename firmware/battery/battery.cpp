#include <Arduino.h>
#include "battery.hpp"

Battery::Battery() {
    this->voltage = this->readVoltage();
}

Battery::~Battery(){
}

float Battery::readVoltage() {
    // Get the current battery voltage. Returns value from 0 - 100.

    // Voltage Divider on FC:
    // R1 = 47 kohm, R2 = 91 kohm

    // Input                -> 0 - 5.004 V
    // Voltage Divider (A0) -> 0 -   3.3 V
    // Analog Read          -> 0 -  1023

    constexpr float R1 = 47;
    constexpr float R2 = 71;
    constexpr float k = 3.3 * (R1 + R2) / R2 / 1023.0;

    Serial.println(analogRead(0)); // Debugging line to check raw analog value
    return (analogRead(0) * k);
}

void Battery::loop() {
    // Use a complementary filter to smoothen voltage readings
    this->voltage = 0.9 * this->voltage + 0.1 * this->readVoltage();
}

float Battery::getVoltage() {
    return this->voltage;
}