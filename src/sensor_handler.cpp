#include "sensor_handler.h"
#include "expander_handler.h"

SensorHandler::SensorHandler(byte hallPin) : pin(hallPin) {}

void SensorHandler::begin() {
    pinMode(pin, INPUT_PULLUP);
}

bool SensorHandler::isArmInPosition() {
    // HW-477 is ACTIVE LOW (LOW when magnet present)
    return (digitalRead(pin) == LOW);
}
