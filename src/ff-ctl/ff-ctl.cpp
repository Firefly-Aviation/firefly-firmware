#include <ESP8266WiFi.h>
#include "ff-ctl.hpp"

FFController::FFController() {
}

FFController::~FFController() {
}

void FFController::setup() {
    server = new WiFiServer(80);
    
    server->begin();
}

void FFController::loop(bool *armed, uint8_t *input_channels) {
    WiFiClient client = server->accept();

    if (client) {
        lastPacketTime = millis();

        byte opcode;
        if (client.readBytes(&opcode, 1)) {
            switch (opcode)
            {
                case 0x00:
                    byte payload;
                    client.readBytes(&payload, 1);
                    *armed = (payload == 1);
                    break;

                case 0x01:
                    client.readBytes((byte*)input_channels, 4);
                    break;
                
                default:
                    break;
            }
        }

        client.stop();
    }
    else if (millis() - lastPacketTime > 1000) {
        // If we haven't received a packet in the last second, disarm and set inputs to safe values
        *armed = false;
        input_channels[0] = 127;
        input_channels[1] = 127;
        input_channels[2] = 127;
        input_channels[3] = 0;
    }
}