#include "display_handler.h"

DisplayHandler::DisplayHandler(int width, int height)
    : oled(width, height, &Wire, OLED_RESET), displayOk(false) {}

void DisplayHandler::begin() {
    // Pass periphBegin=false as the 4th argument to prevent the Adafruit library
    // from calling Wire.begin() with no arguments, which on ESP32 would overwrite 
    // our custom SDA/SCL pins and break the entire I2C bus!
    if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR, true, false)) {
        Serial.println("[DISPLAY] ERROR: SSD1306 not found — running without display.");
        displayOk = false;
        return;
    }
    displayOk = true;
    Serial.println("[DISPLAY] SSD1306 OK.");
    oled.clearDisplay();
    oled.setTextColor(SSD1306_WHITE);
    oled.display();
}

void DisplayHandler::showSplash() {
    if (!displayOk) return;
    oled.clearDisplay();
    oled.setTextSize(2);
    oled.setCursor(10, 10);
    oled.println(F("VINYL"));
    oled.setCursor(10, 35);
    oled.println(F("PLAYER"));
    oled.setTextSize(1);
    oled.setCursor(10, 55);
    oled.println(F("Initializing..."));
    oled.display();
}

void DisplayHandler::showStatus(String wifiStatus, String tagInfo, int volume, bool isPlaying) {
    if (!displayOk) return;
    oled.clearDisplay();

    // Row 0 — Playback state (left) + WiFi (right)
    oled.setTextSize(1);
    oled.setCursor(0, 0);
    oled.print(isPlaying ? F("> PLAY") : F("|| PAUSE"));

    // Right-align WiFi status (each char ~6px wide at size 1)
    String wifiLabel = "WiFi:" + wifiStatus;
    oled.setCursor(SCREEN_WIDTH - (wifiLabel.length() * 6), 0);
    oled.print(wifiLabel);

    // Divider
    oled.drawFastHLine(0, 10, SCREEN_WIDTH, SSD1306_WHITE);

    // Row 1 — Current record label
    oled.setTextSize(1);
    oled.setCursor(0, 14);
    oled.print(F("Record:"));

    // Row 2 — Tag UID (large)
    oled.setTextSize(2);
    oled.setCursor(0, 24);
    if (tagInfo == "") oled.print(F("NONE"));
    else               oled.print(tagInfo.substring(0, 8));

    // Row 3 — Volume bar
    oled.setTextSize(1);
    oled.setCursor(0, 55);
    oled.print(F("VOL:"));

    // Bar: starts at x=30, fills remaining width
    const int BAR_X     = 30;
    const int BAR_W     = SCREEN_WIDTH - BAR_X - 2; // 2px right margin
    int       fillWidth = map(volume, 0, 100, 0, BAR_W);
    oled.drawRect(BAR_X, 55, BAR_W, 8, SSD1306_WHITE);
    oled.fillRect(BAR_X, 55, fillWidth, 8, SSD1306_WHITE);

    oled.display();
}

void DisplayHandler::showMessage(String msg, int duration) {
    if (!displayOk) return;
    oled.clearDisplay();
    oled.setTextSize(1);        // always reset — previous call may have left size 2
    oled.setTextColor(SSD1306_WHITE);
    oled.setCursor(0, 28);      // vertically centred on 64px screen
    oled.println(msg);
    oled.display();
    if (duration > 0) delay(duration);
}
