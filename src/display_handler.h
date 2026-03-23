#ifndef DISPLAY_HANDLER_H
#define DISPLAY_HANDLER_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

class DisplayHandler {
public:
    DisplayHandler(int width, int height);
    void begin();
    void showSplash();
    void showStatus(String wifiStatus, String tagInfo, int volume, bool isPlaying);
    void showMessage(String msg, int duration = 2000);

private:
    Adafruit_SSD1306 oled;
    bool displayOk;
};

#endif
