#ifndef CONFIG_H
#define CONFIG_H

// WiFi Credentials and Server Settings
// These are now defined in your .env file and injected via env_config.py
// Do not define them here.

// Native ESP32-C3 Pins
// Final XIAO ESP32-C3 Pin Mapping
#define I2C_SDA   6   // D4
#define I2C_SCL   7   // D5

#define RFID_SCK  8   // D8
#define RFID_MISO 9   // D9
#define RFID_MOSI 10  // D10
#define RFID_SS   21  // D6 (TX)
#define RFID_RST  -1  // WIRE RST PIN DIRECTLY TO 3.3V!

#define MOTOR_IN1 2   // D0
#define MOTOR_IN2 3   // D1
#define MOTOR_IN3 4   // D2
#define MOTOR_IN4 5   // D3

#define HALL_SENSOR 20 // D7 (RX)

// Toggle Features
#define ENCODER_ENABLED 0  // Set to 1 to enable EC11 encoder
#define BUTTONS_ENABLED 0  // Set to 1 to enable physical buttons (Prev/Next/Play)

// PCF8574 IO Expander Pins (I2C Address usually 0x20 or 0x27)
#define EXPANDER_ADDR 0x20

// OLED Display Settings (I2C Address usually 0x3C)
#define OLED_ADDR   0x3C
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1 // Reset pin # (or -1 if sharing Arduino reset pin)

#define BTN_PREV  0 // P0
#define BTN_NEXT  1 // P1
#define BTN_PLAY  2 // P2
#define ENC_A     3 // P3
#define ENC_B     4 // P4

#endif
