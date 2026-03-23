#ifndef EXPANDER_HANDLER_H
#define EXPANDER_HANDLER_H

#include <Arduino.h>
#include <PCF8574.h>
#include "config.h"

class ExpanderHandler {
public:
    ExpanderHandler(byte address, byte sda, byte scl);
    void begin();
    void update();

    // Callbacks/Events
    bool wasPrevPressed();
    bool wasNextPressed();
    bool wasPlayPressed();
    int getVolumeDelta();
    bool digitalRead(byte pin);

private:
    PCF8574 pcf;
    bool lastBtnPrev, lastBtnNext, lastBtnPlay;
    bool lastEncA, lastEncB;
    bool deviceFound = false;
    int volumeDelta;
    
    bool btnPrevPressed, btnNextPressed, btnPlayPressed;
};

#endif
