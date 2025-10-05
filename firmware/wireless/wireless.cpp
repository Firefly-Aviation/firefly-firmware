#include <ESP8266WiFi.h>
#include <ArduinoOTA.h>
#include "wireless.hpp"
#include "wireless_secret.hpp"

Wireless::Wireless() {
}

Wireless::~Wireless(){
}

void Wireless::setup() {
    Serial.printf("Connecting to %s\n", WIFI_SSID);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.print("Connected to WiFi. IP Address:");
    IPAddress myAddress = WiFi.localIP();
    Serial.println(myAddress);
}

void Wireless::loop() {
}