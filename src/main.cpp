#include <Arduino.h>
#include "config.h"
#include "network_handler.h"
#include "rfid_handler.h"
#include "motor_handler.h"
#include "sensor_handler.h"
#include "expander_handler.h"
#include "display_handler.h"

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
NetworkHandler network;
RFIDHandler    rfid(RFID_SS, RFID_RST);
MotorHandler   motor(MOTOR_IN1, MOTOR_IN2, MOTOR_IN3, MOTOR_IN4);
ExpanderHandler expander(EXPANDER_ADDR, I2C_SDA, I2C_SCL);
SensorHandler  sensor(HALL_SENSOR);
DisplayHandler display(SCREEN_WIDTH, SCREEN_HEIGHT);

String stagedMusicAction = "";
String stagedMusicParam = "";
bool tagCurrentlyStaged = false;

String currentTag  = "";
bool   isPlaying   = false;
int    currentVolume = 50;
int    currentSpeed  = 700;

// ---------------------------------------------------------------------------
void updateDisplay() {
    String wifiStatus = network.isConnected() ? "OK" : "DISC";
    display.showStatus(wifiStatus, currentTag, currentVolume, isPlaying);
}

// ---------------------------------------------------------------------------
void setup() {
    Serial.begin(115200);
    // Wait briefly for USB-CDC to enumerate on ESP32-C3
    int usbTimeout = 0;
    while (!Serial && usbTimeout < 50) { delay(10); usbTimeout++; }
    delay(500);

    Serial.println();
    Serial.println("=========================================");
    Serial.println("        VINYL PLAYER — BOOT START        ");
    Serial.println("=========================================");

    // --- I2C + Display ---
    Wire.begin(I2C_SDA, I2C_SCL);
    Serial.println("[SYS] I2C bus started.");

    Serial.println("[SYS] Scanning I2C bus...");
    int nDevices = 0;
    for (byte addr = 1; addr < 127; addr++) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            Serial.printf("[I2C]   Device found at 0x%02X\n", addr);
            nDevices++;
        }
    }
    if (nDevices == 0) Serial.println("[I2C] WARNING: No I2C devices found.");

    display.begin();
    display.showSplash();

    // --- Network ---
    network.begin();
    network.setupServer(&currentTag, &currentVolume, &isPlaying, &currentSpeed);

    // --- Peripherals ---
    rfid.begin();
    motor.begin();
    sensor.begin();
#if ENCODER_ENABLED || BUTTONS_ENABLED
    expander.begin();
#endif

    updateDisplay();

    Serial.println("=========================================");
    Serial.println("           SYSTEM READY                  ");
    Serial.println("=========================================");
}

// ---------------------------------------------------------------------------
// Track previous states to detect web/button-driven changes
bool lastPlayState   = false;
int  lastVolState    = 50;
int  lastSpeedState  = 100;
bool lastArmState    = false; // Hall sensor edge detection

// Poll timers
unsigned long lastExpanderPoll = 0;
unsigned long lastRfidPoll     = 0;

void loop() {
    unsigned long now = millis();

    // 1. Poll expander (buttons + encoder) every 10ms (100Hz)
#if ENCODER_ENABLED || BUTTONS_ENABLED
    if (now - lastExpanderPoll >= 10) {
        lastExpanderPoll = now;
        expander.update();
        
#if ENCODER_ENABLED
        // 5. Encoder volume adjust (process immediately after expanding)
        int volDelta = expander.getVolumeDelta();
        if (volDelta != 0) {
            currentVolume = constrain(currentVolume + (volDelta * 5), 0, 100);
            Serial.printf("[ENC] Volume delta %+d -> %d\n", volDelta, currentVolume);
        }
#endif

        // 5. Physical buttons (compile-time gated)
#if BUTTONS_ENABLED
        if (expander.wasPlayPressed()) {
            isPlaying = !isPlaying; // state sync block handles the rest
        }

        if (expander.wasNextPressed()) {
            Serial.println("[BTN] Action: NEXT");
            network.sendCommand("NEXT", "");
            display.showMessage("SKIP NEXT", 500);
        }

        if (expander.wasPrevPressed()) {
            Serial.println("[BTN] Action: PREV");
            network.sendCommand("PREV", "");
            display.showMessage("SKIP PREV", 500);
        }
#endif
    }
#endif

    // 2. Detect state changes (from web or physical controls)
    if (isPlaying != lastPlayState) {
        Serial.printf("[SYS] Playback -> %s\n", isPlaying ? "PLAYING" : "PAUSED");
        if (isPlaying) motor.startRotation();
        else           motor.stopRotation();
        updateDisplay();
        lastPlayState = isPlaying;
    }

    if (currentVolume != lastVolState) {
        Serial.printf("[SYS] Volume -> %d\n", currentVolume);
        updateDisplay();
        lastVolState = currentVolume;
    }

    if (currentSpeed != lastSpeedState) {
        Serial.printf("[SYS] Motor Speed -> %d\n", currentSpeed);
        motor.setTargetSpeed(currentSpeed);
        lastSpeedState = currentSpeed;
    }

    // 3. Hall sensor — log on edge, and trigger playback if arm is lowered
    bool armDown = sensor.isArmInPosition();
    if (armDown != lastArmState) {
        Serial.printf("[HALL] Arm %s\n", armDown ? "DOWN (magnet detected)" : "UP (magnet gone)");
        isPlaying = armDown;
        lastArmState = armDown;
        
        if (armDown) {
            if (tagCurrentlyStaged) {
                network.checkAndPlayMusic(stagedMusicAction, stagedMusicParam);
            } else {
                Serial.println("[SYS] Arm is DOWN, but no music tag is staged.");
            }
        } else {
            Serial.println("[SYS] Arm is UP, sending pause command.");
            network.sendPauseCommand();
        }
    }

    // 4. RFID scan every 100ms (10Hz)
    if (now - lastRfidPoll >= 100) {
        lastRfidPoll = now;
        String newTag;
        String tagText;
        if (rfid.checkNewTag(newTag, tagText)) {
            currentTag = newTag;
            updateDisplay();
            
            bool isMusic = false;
            String action = "";
            String param = "";
            
            if (tagText.length() > 0) {
                if (tagText.startsWith("playlist:")) {
                    action = "playlist";
                    param = tagText.substring(9);
                    isMusic = true;
                } else if (tagText.startsWith("album:")) {
                    action = "album";
                    param = tagText.substring(6);
                    isMusic = true;
                } else if (tagText.startsWith("artist:")) {
                    action = "artist";
                    param = tagText.substring(7);
                    isMusic = true;
                } else if (tagText.startsWith("track:")) {
                    action = "title";
                    param = tagText.substring(6);
                    isMusic = true;
                }
            }

            if (isMusic) {
                Serial.printf("[RFID] Tag staged: %s -> %s\n", action.c_str(), param.c_str());
                stagedMusicAction = action;
                stagedMusicParam = param;
                tagCurrentlyStaged = true;
                
                if (isPlaying) {
                    Serial.println("[SYS] Arm is already down. Triggering playback for newly staged tag.");
                    network.checkAndPlayMusic(stagedMusicAction, stagedMusicParam);
                }
            } else {
                Serial.printf("[RFID] Sending tag to server: %s\n", currentTag.c_str());
                network.sendCommand("TAG", tagText.length() > 0 ? tagText : currentTag);
            }
        }
    }

    // 6. Keep motor stepping (must run unconditionally for deceleration to work)
    motor.run(isPlaying);
}
