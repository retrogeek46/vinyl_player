#ifndef SENSOR_HANDLER_H
#define SENSOR_HANDLER_H

#include <Arduino.h>
#include "config.h"

class SensorHandler {
public:
    SensorHandler(byte hallPin);
    void begin();
    bool isArmInPosition();

private:
    byte pin;
};

#endif
