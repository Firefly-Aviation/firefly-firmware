#include "wireless.hpp"

Wireless wireless;

void setup() {
    Serial.begin(115200);

    wireless.setup();
}

void loop() {
    wireless.loop();

    delay(1000);
    Serial.println("Hello World");
}