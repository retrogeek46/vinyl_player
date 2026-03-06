#include <Arduino.h>
#include "config.h"
#include "network_handler.h"
#include "rfid_handler.h"
#include "motor_handler.h"
#include "sensor_handler.h"
#include "expander_handler.h"

// Globals
NetworkHandler network;
RFIDHandler rfid(RFID_SS, RFID_RST);
MotorHandler motor(MOTOR_IN1, MOTOR_IN2, MOTOR_IN3, MOTOR_IN4);
SensorHandler sensor(HALL_SENSOR);
ExpanderHandler expander(EXPANDER_ADDR, I2C_SDA, I2C_SCL);

String currentTag = "";
bool isPlaying = false;
int currentVolume = 50;

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("--- Vinyl Player Starting ---");

    // Initialize modules
    network.begin();
    rfid.begin();
    motor.begin();
    sensor.begin();
    expander.begin();

    Serial.println("System Ready.");
}

void loop() {
    // 1. Update control interfaces
    expander.update();

    // 2. Check for new RFID tags
    String newTag;
    if (rfid.checkNewTag(newTag)) {
        if (newTag != currentTag) {
            Serial.println("New Record Detected: " + newTag);
            currentTag = newTag;
            // If arm is already down, play immediately
            if (sensor.isArmInPosition()) {
                network.sendCommand("PLAY_TAG", currentTag);
                motor.startRotation();
                isPlaying = true;
            }
        }
    }

    // 3. Handle Arm Position (Play/Pause logic)
    bool armDown = sensor.isArmInPosition();
    if (armDown && !isPlaying && currentTag != "") {
        Serial.println("Arm Down - Playing");
        network.sendCommand("PLAY", currentTag);
        motor.startRotation();
        isPlaying = true;
    } else if (!armDown && isPlaying) {
        Serial.println("Arm Up - Pausing");
        network.sendCommand("PAUSE", "");
        motor.stopRotation();
        isPlaying = false;
    }

    // 4. Handle Physical Buttons
    if (expander.wasPlayPressed()) {
        Serial.println("Button: Play/Pause Toggled");
        network.sendCommand("TOGGLE_PLAYBACK", "");
    }
    if (expander.wasPrevPressed()) {
        Serial.println("Button: Previous");
        network.sendCommand("PREV", "");
    }
    if (expander.wasNextPressed()) {
        Serial.println("Button: Next");
        network.sendCommand("NEXT", "");
    }

    // 5. Handle Volume Encoder
    int volDelta = expander.getVolumeDelta();
    if (volDelta != 0) {
        currentVolume = constrain(currentVolume + (volDelta * 5), 0, 100);
        Serial.printf("Volume changed: %d\n", currentVolume);
        network.sendCommand("VOLUME", String(currentVolume));
    }

    // 6. Keep motor spinning if active
    if (isPlaying) {
        motor.run();
    }
}
