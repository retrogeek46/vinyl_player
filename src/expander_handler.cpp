#include "expander_handler.h"

ExpanderHandler::ExpanderHandler(byte address, byte sda, byte scl)
    : pcf(address, sda, scl) {
    lastBtnPrev = lastBtnNext = lastBtnPlay = true; // Pullup default
    lastEncA = lastEncB = true;
    volumeDelta = 0;
    btnPrevPressed = btnNextPressed = btnPlayPressed = false;
}

void ExpanderHandler::begin() {
    pcf.pinMode(P0, INPUT);
    pcf.pinMode(P1, INPUT);
    pcf.pinMode(P2, INPUT);
    pcf.pinMode(P3, INPUT); // Encoder A
    pcf.pinMode(P4, INPUT); // Encoder B
    pcf.pinMode(P5, INPUT); // (reserved)

    if (pcf.begin()) {
        deviceFound = true;
        Serial.println("[I2C] PCF8574 expander found and initialized.");
    } else {
        deviceFound = false;
        Serial.printf("[I2C] ERROR: PCF8574 not found at address 0x%02X. Check wiring.\n", EXPANDER_ADDR);
    }
}

void ExpanderHandler::update() {
    if (!deviceFound) return;

    PCF8574::DigitalInput di = pcf.digitalReadAll();

#if BUTTONS_ENABLED
    // Button Prev (P0) — active LOW
    bool curPrev = di.p0;
    if (lastBtnPrev == HIGH && curPrev == LOW) {
        btnPrevPressed = true;
        Serial.println("[BTN] PREV pressed");
    }
    lastBtnPrev = curPrev;

    // Button Next (P1) — active LOW
    bool curNext = di.p1;
    if (lastBtnNext == HIGH && curNext == LOW) {
        btnNextPressed = true;
        Serial.println("[BTN] NEXT pressed");
    }
    lastBtnNext = curNext;

    // Button Play (P2) — active LOW
    bool curPlay = di.p2;
    if (lastBtnPlay == HIGH && curPlay == LOW) {
        btnPlayPressed = true;
        Serial.println("[BTN] PLAY pressed");
    }
    lastBtnPlay = curPlay;
#endif

#if ENCODER_ENABLED
    bool curEncA = di.p3;
    bool curEncB = di.p4;

    if (curEncA != lastEncA) {
        if (curEncA == LOW) {
            if (curEncB == HIGH) volumeDelta++;
            else                 volumeDelta--;
        }
    }
    lastEncA = curEncA;
    lastEncB = curEncB;
#endif
}

bool ExpanderHandler::wasPrevPressed() {
    bool res = btnPrevPressed;
    btnPrevPressed = false;
    return res;
}

bool ExpanderHandler::wasNextPressed() {
    bool res = btnNextPressed;
    btnNextPressed = false;
    return res;
}

bool ExpanderHandler::wasPlayPressed() {
    bool res = btnPlayPressed;
    btnPlayPressed = false;
    return res;
}

int ExpanderHandler::getVolumeDelta() {
    int res = volumeDelta;
    volumeDelta = 0;
    return res;
}

bool ExpanderHandler::digitalRead(byte pin) {
    if (!deviceFound) return HIGH;
    return pcf.digitalRead(pin);
}
