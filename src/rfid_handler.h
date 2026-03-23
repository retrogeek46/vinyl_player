#ifndef RFID_HANDLER_H
#define RFID_HANDLER_H

#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include "config.h"

class RFIDHandler {
public:
    RFIDHandler(byte ssPin, byte rstPin);
    void begin();
    bool checkNewTag(String &tagUID, String &tagText);

private:
    MFRC522 mfrc522;
    String readMifareNdefText();
    String readNtagNdefText();
};

#endif
