#ifndef CONFIG_H
#define CONFIG_H

// WiFi Credentials and Server Settings
// These are now defined in your .env file and injected via env_config.py
// Do not define them here.

// Native ESP32-C3 Pins
#define RFID_SCK  8
#define RFID_MISO 9
#define RFID_MOSI 10
#define RFID_SS   2  // Labeled D0
#define RFID_RST  4  // Labeled D2

#define I2C_SDA   6  // Labeled SDA
#define I2C_SCL   7  // Labeled SCL

#define MOTOR_IN1 0
#define MOTOR_IN2 1
#define MOTOR_IN3 3  // Labeled D1
#define MOTOR_IN4 20 // Labeled RX

#define HALL_SENSOR 5 // Labeled A3/D3

// PCF8574 IO Expander Pins (I2C Address usually 0x20 or 0x27)
#define EXPANDER_ADDR 0x20

#define BTN_PREV  0 // P0
#define BTN_NEXT  1 // P1
#define BTN_PLAY  2 // P2
#define ENC_A     3 // P3
#define ENC_B     4 // P4

#endif
