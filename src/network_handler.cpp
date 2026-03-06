#include "network_handler.h"

void NetworkHandler::begin() {
    Serial.print("Connecting to WiFi: ");
    Serial.println(ssid);
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi Connected");
}

bool NetworkHandler::isConnected() {
    return (WiFi.status() == WL_CONNECTED);
}

void NetworkHandler::sendCommand(String type, String value) {
    if (!isConnected()) {
        Serial.println("WiFi disconnected, cannot send command");
        return;
    }

    HTTPClient http;
    http.begin(SERVER_URL);
    http.addHeader("Content-Type", "application/json");

    String jsonPayload = "{\"type\":\"" + type + "\", \"value\":\"" + value + "\"}";
    int httpResponseCode = http.POST(jsonPayload);

    if (httpResponseCode > 0) {
        Serial.printf("Command sent: %s, Response: %d\n", type.c_str(), httpResponseCode);
    } else {
        Serial.printf("Error sending command: %s\n", http.errorToString(httpResponseCode).c_str());
    }
    http.end();
}
