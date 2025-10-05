#pragma once
#include <ESP8266WiFi.h>

class FFController {
    private:
        WiFiServer* server;
        unsigned long lastPacketTime;

    public:
        FFController();
        ~FFController();
        void setup();
        void loop(bool *armed, uint8_t *input_channels);
};