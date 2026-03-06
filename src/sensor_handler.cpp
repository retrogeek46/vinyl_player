#include "sensor_handler.h"

SensorHandler::SensorHandler(byte hallPin) : pin(hallPin) {}

void SensorHandler::begin() {
    pinMode(pin, INPUT_PULLUP);
}

bool SensorHandler::isArmInPosition() {
    // Hall sensors are usually active low when magnet is detected
    return digitalRead(pin) == LOW;
}
