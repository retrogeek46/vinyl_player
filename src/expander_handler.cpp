#include "expander_handler.h"

ExpanderHandler::ExpanderHandler(byte address, byte sda, byte scl) 
    : pcf(address, sda, scl) {
    lastBtnPrev = lastBtnNext = lastBtnPlay = true; // Pullup
    lastEncA = true;
    volumeDelta = 0;
    btnPrevPressed = btnNextPressed = btnPlayPressed = false;
}

void ExpanderHandler::begin() {
    pcf.pinMode(P0, INPUT);
    pcf.pinMode(P1, INPUT);
    pcf.pinMode(P2, INPUT);
    pcf.pinMode(P3, INPUT); // Encoder A
    pcf.pinMode(P4, INPUT); // Encoder B
    pcf.begin();
}

void ExpanderHandler::update() {
    // Read all pins
    PCF8574::DigitalInput di = pcf.digitalReadAll();

    // Button Prev (P0)
    bool curPrev = di.p0;
    if (lastBtnPrev == HIGH && curPrev == LOW) btnPrevPressed = true;
    lastBtnPrev = curPrev;

    // Button Next (P1)
    bool curNext = di.p1;
    if (lastBtnNext == HIGH && curNext == LOW) btnNextPressed = true;
    lastBtnNext = curNext;

    // Button Play (P2)
    bool curPlay = di.p2;
    if (lastBtnPlay == HIGH && curPlay == LOW) btnPlayPressed = true;
    lastBtnPlay = curPlay;

    // Encoder (P3, P4) - Simple state machine for quadrature
    bool curEncA = di.p3;
    if (curEncA != lastEncA) {
        if (curEncA == LOW) {
            if (di.p4 == HIGH) volumeDelta++;
            else volumeDelta--;
        }
    }
    lastEncA = curEncA;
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
