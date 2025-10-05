#include "battery.hpp"

Battery battery;

void setup() {
    Serial.begin(115200);
}

void loop() {
    battery.loop();
    Serial.print("Battery Voltage: ");
    Serial.println(battery.getVoltage());
    delay(1000);
}