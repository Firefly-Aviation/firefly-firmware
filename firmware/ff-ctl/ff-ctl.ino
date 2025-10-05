#include "ff-ctl.hpp"
#include <ESP8266WiFi.h>
#include <wireless.hpp>

Wireless wireless;
FFController ffctl;

bool armed;
uint8_t input_channels[4];

void setup() {
    Serial.begin(9600);

    wireless.setup();
    ffctl.setup();
}

void loop() {
    wireless.loop();
    ffctl.loop(&armed, input_channels);

    Serial.printf("Armed: %d, Roll: %d, Pitch: %d, Yaw: %d, Thrust: %d\n", armed, input_channels[0], input_channels[1], input_channels[2], input_channels[3]);
}