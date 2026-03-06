#ifndef NETWORK_HANDLER_H
#define NETWORK_HANDLER_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include "config.h"

class NetworkHandler {
public:
    void begin();
    bool isConnected();
    void sendCommand(String type, String value);

private:
    const char* ssid = WIFI_SSID;
    const char* password = WIFI_PASSWORD;
};

#endif
