#include "motor_handler.h"

MotorHandler::MotorHandler(byte in1, byte in2, byte in3, byte in4) 
    : stepper(AccelStepper::HALF4WIRE, in1, in3, in2, in4) {}

void MotorHandler::begin() {
    stepper.setMaxSpeed(500); // 28BYJ-48 is slower due to high gear ratio
    stepper.setAcceleration(200);
}

void MotorHandler::startRotation() {
    stepper.setSpeed(600); // 33.3 RPM equivalent steps per second
}

void MotorHandler::stopRotation() {
    stepper.setSpeed(0);
}

void MotorHandler::run() {
    stepper.runSpeed();
}
