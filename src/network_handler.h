#ifndef NETWORK_HANDLER_H
#define NETWORK_HANDLER_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ESPAsyncWebServer.h>
#include "config.h"

class NetworkHandler {
public:
    NetworkHandler() : server(80) {} // Initialize server on port 80
    
    void begin();
    bool isConnected();
    void sendCommand(String type, String value);
    void sendMusicCommand(String action, String param);
    
    void checkAndPlayMusic(String action, String param);
    void sendPauseCommand();
    void sendResumeCommand();
    
    // Server methods
    void setupServer(String* currentTag, int* volume, bool* isPlaying, int* speed);

private:
    const char* ssid = WIFI_SSID;
    const char* password = WIFI_PASSWORD;
    AsyncWebServer server;
};

#endif
