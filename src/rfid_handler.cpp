#include "rfid_handler.h"

RFIDHandler::RFIDHandler(byte ssPin, byte rstPin) : mfrc522(ssPin, rstPin) {}

void RFIDHandler::begin() {
    // Explicitly specify custom SPI pins for XIAO ESP32-C3
    SPI.begin(RFID_SCK, RFID_MISO, RFID_MOSI, RFID_SS);
    mfrc522.PCD_Init();

    byte ver = mfrc522.PCD_ReadRegister(mfrc522.VersionReg);
    if (ver == 0x00 || ver == 0xFF) {
        Serial.println("[RFID] ERROR: Reader not found — check wiring!");
    } else {
        Serial.printf("[RFID] Reader OK (firmware v0x%02X)\n", ver);
    }
}

bool RFIDHandler::checkNewTag(String &tagUID, String &tagText) {
    if (!mfrc522.PICC_IsNewCardPresent()) return false;
    if (!mfrc522.PICC_ReadCardSerial())   return false;

    tagUID = "";
    for (byte i = 0; i < mfrc522.uid.size; i++) {
        tagUID += String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
        tagUID += String(mfrc522.uid.uidByte[i], HEX);
    }
    tagUID.toUpperCase();
    Serial.printf("[RFID] Tag detected: %s\n", tagUID.c_str());

    tagText = "";
    if (mfrc522.uid.size == 7) {
        tagText = readNtagNdefText();
    } else if (mfrc522.uid.size == 4) {
        tagText = readMifareNdefText();
    }

    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
    return true;
}

String RFIDHandler::readMifareNdefText() {
    String text = "";
    byte keys[][6] = {
        {0xD3, 0xF7, 0xD3, 0xF7, 0xD3, 0xF7},
        {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
        {0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5},
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    };

    MFRC522::MIFARE_Key key;
    bool authenticated = false;
    byte blockAddr = -1;
    byte possibleStartBlocks[] = {4, 8}; 
  
    for (byte startBlock : possibleStartBlocks) {
        if (authenticated) break;
        for (int k = 0; k < 4; k++) {
            for (int i = 0; i < 6; i++) key.keyByte[i] = keys[k][i];
            MFRC522::StatusCode status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, startBlock, &key, &(mfrc522.uid));
            if (status == MFRC522::STATUS_OK) {
                authenticated = true;
                blockAddr = startBlock;
                Serial.printf("[RFID] Authenticated MIFARE block %d\n", startBlock);
                break;
            }
        }
    }

    if (!authenticated) {
        Serial.println("[RFID] Failed to authenticate Mifare Classic. Cannot read NDEF.");
        return "";
    }

    byte buffer[54];
    byte size = 18;
    int bufIdx = 0;
  
    for (byte b = blockAddr; b < blockAddr + 3; b++) {
        if (b % 4 == 3) continue;
        size = 18;
        if (mfrc522.MIFARE_Read(b, &buffer[bufIdx], &size) == MFRC522::STATUS_OK) {
            bufIdx += 16;
        } else {
            Serial.printf("[RFID] Failed to read block %d\n", b);
            break;
        }
    }
  
    if (bufIdx == 0) return "";
  
    int ndefStart = -1;
    int i = 0;
    while (i < bufIdx - 1) {
        if (buffer[i] == 0x00) i++;
        else if (buffer[i] == 0x03) { ndefStart = i; break; }
        else if (buffer[i] == 0xFE) break;
        else {
            int tlvLen = buffer[i + 1];
            if (tlvLen == 0xFF) { tlvLen = (buffer[i+2] << 8) | buffer[i+3]; i += 4 + tlvLen; }
            else i += 2 + tlvLen;
        }
    }
  
    if (ndefStart == -1) return "";
  
    int recordStart = ndefStart + 2;
    byte payloadLen = buffer[recordStart + 2];
  
    if (recordStart + 3 < bufIdx && buffer[recordStart + 3] == 0x54) {
        int langLen = buffer[recordStart + 4] & 0x3F;
        int textStart = recordStart + 5 + langLen;
        int textLength = payloadLen - langLen - 1;
        
        if (textStart + textLength <= bufIdx) {
            for (int j = 0; j < textLength; j++) text += (char)buffer[textStart + j];
            Serial.printf("[RFID] Extracted text: '%s'\n", text.c_str());
        }
    }
    return text;
}

String RFIDHandler::readNtagNdefText() {
    String text = "";
    byte fullBuffer[64];
    int bufIdx = 0;
  
    for (byte page = 4; page <= 12; page += 4) {
        byte size = 18;
        if (mfrc522.MIFARE_Read(page, &fullBuffer[bufIdx], &size) == MFRC522::STATUS_OK) {
            bufIdx += 16;
        } else {
            break;
        }
    }
  
    if (bufIdx == 0) return "";

    int ndefStart = -1;
    int i = 0;
    while (i < bufIdx - 1) {
        if (fullBuffer[i] == 0x00) i++;
        else if (fullBuffer[i] == 0x03) { ndefStart = i; break; }
        else if (fullBuffer[i] == 0xFE) break;
        else {
            int tlvLen = fullBuffer[i + 1];
            if (tlvLen == 0xFF) { tlvLen = (fullBuffer[i+2] << 8) | fullBuffer[i+3]; i += 4 + tlvLen; }
            else i += 2 + tlvLen;
        }
    }
  
    if (ndefStart == -1) return "";
  
    int ndefLength = fullBuffer[ndefStart + 1];
    if (ndefLength <= 0 || ndefLength == 0xFF) return "";
  
    int recordStart = ndefStart + 2;
    byte payloadLen = fullBuffer[recordStart + 2];
  
    if (recordStart + 3 < bufIdx && fullBuffer[recordStart + 3] == 0x54) {
        int langLen = fullBuffer[recordStart + 4] & 0x3F;
        int textStart = recordStart + 5 + langLen;
        int textLength = payloadLen - langLen - 1;
        
        if (textStart + textLength <= bufIdx) {
            for (int j = 0; j < textLength; j++) text += (char)fullBuffer[textStart + j];
            Serial.printf("[RFID] Extracted NTAG text: '%s'\n", text.c_str());
        }
    }
    return text;
}
