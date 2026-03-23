#include "network_handler.h"

#include <ArduinoJson.h>
#include "dashboard_html.h"

void NetworkHandler::begin() {
    Serial.printf("[WIFI] Connecting to SSID: %s", ssid);

    IPAddress staticIP(192, 168, 1, 247);
    IPAddress gateway(192, 168, 1, 1);
    IPAddress subnet(255, 255, 255, 0);
    IPAddress dns(192, 168, 1, 1);

    if (!WiFi.config(staticIP, gateway, subnet, dns)) {
        Serial.println("[WIFI] ERROR: Static IP config failed.");
    }

    WiFi.begin(ssid, password);

    int timeout = 0;
    while (WiFi.status() != WL_CONNECTED && timeout < 20) {
        delay(1000);
        Serial.print(".");
        timeout++;
    }
    Serial.println(); // newline after dots

    if (WiFi.status() == WL_CONNECTED) {
        Serial.printf("[WIFI] Connected! IP: %s\n", WiFi.localIP().toString().c_str());
    } else {
        Serial.println("[WIFI] ERROR: Connection failed. Check SSID/password in .env");
    }
}

bool NetworkHandler::isConnected() {
    return (WiFi.status() == WL_CONNECTED);
}

void NetworkHandler::setupServer(String* currentTag, int* volume, bool* isPlaying, int* speed) {
    // Dashboard
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(200, "text/html", DASHBOARD_HTML);
    });

    // Status endpoint
    server.on("/status", HTTP_GET, [currentTag, volume, isPlaying, speed](AsyncWebServerRequest *request){
        JsonDocument doc;
        doc["tag"]     = *currentTag;
        doc["volume"]  = *volume;
        doc["playing"] = *isPlaying;
        doc["speed"]   = *speed;
        String response;
        serializeJson(doc, response);
        request->send(200, "application/json", response);
    });

    // Control endpoint
    server.on("/api/control", HTTP_POST,
        [](AsyncWebServerRequest *request){},
        NULL,
        [currentTag, volume, isPlaying, speed](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total){
            JsonDocument doc;
            deserializeJson(doc, (const char*)data);

            String type  = doc["type"];
            String value = doc["value"];
            Serial.printf("[SERVER] Command received: %s (%s)\n", type.c_str(), value.c_str());

            if (type == "TOGGLE") {
                *isPlaying = !(*isPlaying);
                Serial.printf("[SERVER] isPlaying -> %s\n", *isPlaying ? "true" : "false");
            } else if (type == "VOLUME") {
                *volume = value.toInt();
                Serial.printf("[SERVER] Volume -> %d\n", *volume);
            } else if (type == "SPEED") {
                *speed = value.toInt();
                Serial.printf("[SERVER] Speed -> %d\n", *speed);
            }

            request->send(200, "application/json", "{\"status\":\"ok\"}");
        }
    );

    DefaultHeaders::Instance().addHeader("Access-Control-Allow-Origin", "*");
    server.begin();
    Serial.println("[SERVER] Web server started on port 80.");
}

void NetworkHandler::sendCommand(String type, String value) {
    if (!isConnected()) {
        Serial.println("[SERVER] sendCommand skipped — not connected.");
        return;
    }
    HTTPClient http;
    http.begin(SERVER_URL);
    http.addHeader("Content-Type", "application/json");
    String payload = "{\"type\":\"" + type + "\", \"value\":\"" + value + "\"}";
    int code = http.POST(payload);
    Serial.printf("[SERVER] POST %s -> HTTP %d\n", type.c_str(), code);
    http.end();
}

void NetworkHandler::sendMusicCommand(String action, String param) {
    if (!isConnected()) {
        Serial.println("[SERVER] sendMusicCommand skipped \x97 not connected.");
        return;
    }
    HTTPClient http;
    String url = String(SERVER_URL);
    if (!url.endsWith("/")) {
        url += "/";
    }
    url += "play";
    
    http.begin(url);
    http.addHeader("Content-Type", "application/json");
    String payload = "{\"" + action + "\":\"" + param + "\"}";
    int code = http.POST(payload);
    
    if (code > 0) {
        Serial.printf("[SERVER] Music API POST %s -> HTTP %d\n", action.c_str(), code);
    } else {
        Serial.printf("[SERVER] Music API POST %s -> FAILED: %s\n", action.c_str(), http.errorToString(code).c_str());
    }
    http.end();
}

void NetworkHandler::sendPauseCommand() {
    if (!isConnected()) return;
    HTTPClient http;
    String url = String(SERVER_URL);
    if (!url.endsWith("/")) url += "/";
    url += "pause";
    http.begin(url);
    int code = http.POST("{}");
    Serial.printf("[SERVER] Music API POST pause -> HTTP %d\n", code);
    http.end();
}

void NetworkHandler::sendResumeCommand() {
    if (!isConnected()) return;
    HTTPClient http;
    String url = String(SERVER_URL);
    if (!url.endsWith("/")) url += "/";
    url += "play";
    http.begin(url);
    int code = http.POST("{}");
    Serial.printf("[SERVER] Music API POST resume -> HTTP %d\n", code);
    http.end();
}

void NetworkHandler::checkAndPlayMusic(String action, String param) {
    if (!isConnected()) return;
    HTTPClient http;
    String url = String(SERVER_URL);
    if (!url.endsWith("/")) url += "/";
    url += "status";
    
    http.begin(url);
    int code = http.GET();
    bool match = false;
    
    if (code == 200) {
        String payload = http.getString();
        JsonDocument doc;
        deserializeJson(doc, payload);
        
        String curTitle = doc["title"].as<String>();
        String curAlbum = doc["album"].as<String>();
        String curArtist = doc["artist"].as<String>();
        String curPlaylist = doc["playlist"].as<String>();
        
        curTitle.toLowerCase();
        curAlbum.toLowerCase();
        curArtist.toLowerCase();
        curPlaylist.toLowerCase();
        String searchParam = param;
        searchParam.toLowerCase();
        
        if (action == "title" && curTitle.indexOf(searchParam) != -1) match = true;
        else if (action == "album" && curAlbum.indexOf(searchParam) != -1) match = true;
        else if (action == "artist" && curArtist.indexOf(searchParam) != -1) match = true;
        else if (action == "playlist" && curPlaylist.indexOf(searchParam) != -1) match = true;
    }
    http.end();
    
    if (match) {
        Serial.printf("[SERVER] Track matches tag '%s'. Resuming playback.\n", param.c_str());
        sendResumeCommand();
    } else {
        Serial.printf("[SERVER] Track does not match tag '%s'. Starting fresh playback.\n", param.c_str());
        sendMusicCommand(action, param);
    }
}
