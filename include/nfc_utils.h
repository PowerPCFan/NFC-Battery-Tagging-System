#pragma once
#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ArduinoJson.h>

#define RC522_SS_PIN   5
#define RC522_RST_PIN  22
#define RC522_SCK_PIN  18
#define RC522_MOSI_PIN 23
#define RC522_MISO_PIN 19

inline MFRC522 mfrc522(RC522_SS_PIN, RC522_RST_PIN);

inline void initNFC() {
    SPI.begin(RC522_SCK_PIN, RC522_MISO_PIN, RC522_MOSI_PIN, RC522_SS_PIN);
    mfrc522.PCD_Init();
    delay(50);
    mfrc522.PCD_SetAntennaGain(MFRC522::RxGain_max);
}

inline String formatUID(MFRC522::Uid *uid) {
    String str = "0x";
    for (byte i = 0; i < uid->size; i++) {
        if (uid->uidByte[i] < 0x10) str += "0";
        str += String(uid->uidByte[i], HEX);
    }
    str.toUpperCase();
    return str;
}

inline String readLineWithEcho() {
    String buffer = "";
    while (true) {
        if (Serial.available()) {
            char c = Serial.read();
            if (c == '\r' || c == '\n') {
                if (buffer.length() > 0) {
                    Serial.println();
                    break;
                }
            } else if (c == '\b' || c == 127) {
                if (buffer.length() > 0) {
                    buffer.remove(buffer.length() - 1);
                    Serial.print("\b \b");
                }
            } else if (c >= 32 && c <= 126) {
                buffer += c;
                Serial.print(c);
            }
        }
        delay(10);
    }
    buffer.trim();
    return buffer;
}

inline bool authenticateSector(byte blockAddr) {
    mfrc522.PCD_StopCrypto1();

    MFRC522::MIFARE_Key key;
    byte keys[][6] = {
        {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
        {0xD3, 0xF7, 0xD3, 0xF7, 0xD3, 0xF7},
        {0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5}
    };

    for (int k = 0; k < 3; k++) {
        memcpy(key.keyByte, keys[k], 6);
        if (mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, blockAddr, &key, &(mfrc522.uid)) == MFRC522::STATUS_OK) {
            return true;
        }
    }
    return false;
}

inline bool readPayload(String &output) {
    output = "";
    MFRC522::PICC_Type piccType = mfrc522.PICC_GetType(mfrc522.uid.sak);
    byte buffer[18];
    byte size = sizeof(buffer);

    if (piccType == MFRC522::PICC_TYPE_MIFARE_UL) {
        for (byte page = 4; page <= 12; page += 4) {
            if (mfrc522.MIFARE_Read(page, buffer, &size) != MFRC522::STATUS_OK) return false;
            for (byte i = 0; i < 16; i++) {
                if (buffer[i] == 0) return true;
                output += (char)buffer[i];
            }
        }
        return true;
    } else {
        if (!authenticateSector(4)) return false;
        for (byte block = 4; block <= 5; block++) {
            size = sizeof(buffer);
            if (mfrc522.MIFARE_Read(block, buffer, &size) != MFRC522::STATUS_OK) return false;
            for (byte i = 0; i < 16; i++) {
                if (buffer[i] == 0) return true;
                output += (char)buffer[i];
            }
        }
        return true;
    }
}

inline bool writePayload(const String &payload) {
    MFRC522::PICC_Type piccType = mfrc522.PICC_GetType(mfrc522.uid.sak);

    if (piccType == MFRC522::PICC_TYPE_MIFARE_UL) {
        byte buffer[4];
        for (int i = 0; i < (int)payload.length() + 1; i += 4) {
            byte page = 4 + (i / 4);
            for (byte b = 0; b < 4; b++) {
                buffer[b] = (i + b < payload.length()) ? payload[i + b] : 0;
            }
            if (mfrc522.MIFARE_Ultralight_Write(page, buffer, 4) != MFRC522::STATUS_OK) return false;
            delay(15);
        }
        return true;
    } else {
        if (!authenticateSector(4)) return false;
        byte buffer[16];
        for (int blk = 0; blk < 2; blk++) {
            for (byte b = 0; b < 16; b++) {
                int idx = (blk * 16) + b;
                buffer[b] = (idx < payload.length()) ? payload[idx] : 0;
            }
            if (mfrc522.MIFARE_Write(4 + blk, buffer, 16) != MFRC522::STATUS_OK) return false;
            delay(15);
        }
        return true;
    }
}

inline bool eraseTag() {
    MFRC522::PICC_Type piccType = mfrc522.PICC_GetType(mfrc522.uid.sak);

    if (piccType == MFRC522::PICC_TYPE_MIFARE_UL) {
        byte pageBuf[4] = {0};
        for (byte page = 4; page <= 12; page++) {
            if (mfrc522.MIFARE_Ultralight_Write(page, pageBuf, 4) != MFRC522::STATUS_OK) return false;
            delay(15);
        }
        return true;
    } else {
        if (!authenticateSector(4)) return false;
        byte zeroBuf[16] = {0};
        for (byte blk = 4; blk <= 5; blk++) {
            if (mfrc522.MIFARE_Write(blk, zeroBuf, 16) != MFRC522::STATUS_OK) return false;
            delay(15);
        }
        return true;
    }
}

inline bool selectTag() {
    mfrc522.PCD_StopCrypto1();

    if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
        return true;
    }

    byte bufferATQA[2];
    byte bufferSize = sizeof(bufferATQA);
    if (mfrc522.PICC_WakeupA(bufferATQA, &bufferSize) == MFRC522::STATUS_OK) {
        if (mfrc522.PICC_ReadCardSerial()) {
            return true;
        }
    }
    return false;
}

inline bool writePayloadWithRetry(const String &payload, int maxAttempts = 10) {
    for (int attempt = 0; attempt < maxAttempts; attempt++) {
        selectTag();
        if (writePayload(payload)) {
            return true;
        }
        delay(25);
    }
    return false;
}

inline bool eraseTagWithRetry(int maxAttempts = 10) {
    for (int attempt = 0; attempt < maxAttempts; attempt++) {
        selectTag();
        if (eraseTag()) {
            return true;
        }
        delay(25);
    }
    return false;
}
