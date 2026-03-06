#include "rfid_handler.h"

RFIDHandler::RFIDHandler(byte ssPin, byte rstPin) : mfrc522(ssPin, rstPin) {}

void RFIDHandler::begin() {
    SPI.begin();
    mfrc522.PCD_Init();
    Serial.println("RFID Reader Initialized");
}

bool RFIDHandler::checkNewTag(String &tagUID) {
    // Reset the loop if no new card present on the sensor/reader. This saves the entire process when idle.
    if (!mfrc522.PICC_IsNewCardPresent()) {
        return false;
    }

    // Select one of the cards
    if (!mfrc522.PICC_ReadCardSerial()) {
        return false;
    }

    tagUID = "";
    for (byte i = 0; i < mfrc522.uid.size; i++) {
        tagUID += String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
        tagUID += String(mfrc522.uid.uidByte[i], HEX);
    }
    tagUID.toUpperCase();

    // Stop reading
    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();

    return true;
}
