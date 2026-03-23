#include "motor_handler.h"

MotorHandler::MotorHandler(byte in1, byte in2, byte in3, byte in4)
    : stepper(AccelStepper::HALF4WIRE, in1, in3, in2, in4) {}

void MotorHandler::begin() {
    pinMode(MOTOR_IN1, OUTPUT);
    pinMode(MOTOR_IN2, OUTPUT);
    pinMode(MOTOR_IN3, OUTPUT);
    pinMode(MOTOR_IN4, OUTPUT);

    digitalWrite(MOTOR_IN1, LOW);
    digitalWrite(MOTOR_IN2, LOW);
    digitalWrite(MOTOR_IN3, LOW);
    digitalWrite(MOTOR_IN4, LOW);

    stepper.setMaxSpeed(100);
    stepper.setAcceleration(500);
    Serial.println("[MOTOR] Stepper initialized (max 100 steps/s, HALF STEP).");
}

void MotorHandler::startRotation() {
    Serial.println("[MOTOR] START");
    // To rotate infinitely with acceleration, we just give it a massive target position
    // and keep pushing that target forward in run()
    stepper.move(1000000); 
}

void MotorHandler::stopRotation() {
    Serial.println("[MOTOR] STOP");
    // Stop smoothly using acceleration
    stepper.stop();
}

void MotorHandler::setTargetSpeed(int speed) {
    stepper.setMaxSpeed(speed);
    Serial.printf("[MOTOR] Target speed updated to %d\n", speed);
}

void MotorHandler::run(bool isPlaying) {
    // If we're playing, keep pushing the target so it never reaches it
    if (isPlaying) {
        if (stepper.distanceToGo() < 100000) {
            stepper.move(1000000); 
        }
    }
    
    // ALWAYS call run() so AccelStepper can compute deceleration smoothly!
    stepper.run();
}
