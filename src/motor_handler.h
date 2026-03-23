#ifndef MOTOR_HANDLER_H
#define MOTOR_HANDLER_H

#include <Arduino.h>
#include <AccelStepper.h>
#include "config.h"

class MotorHandler {
public:
    MotorHandler(byte in1, byte in2, byte in3, byte in4);
    void begin();
    void startRotation();
    void stopRotation();
    void setTargetSpeed(int speed);
    void run(bool isPlaying);

private:
    AccelStepper stepper;
};

#endif
