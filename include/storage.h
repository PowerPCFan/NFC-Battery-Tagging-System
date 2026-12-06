#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include "hardware.h"

inline MFRC522::StatusCode lastNfcError = MFRC522::STATUS_OK;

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
        lastNfcError = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, blockAddr, &key, &(mfrc522.uid));
        if (lastNfcError == MFRC522::STATUS_OK) {
            return true;
        }
    }
    return false;
}

inline bool readPayload(String &output) {
    output = "";
    byte buffer[18];

    if (isNTAG()) {
        for (byte page = 4; page <= 8; page += 4) {
            byte size = sizeof(buffer);
            lastNfcError = mfrc522.MIFARE_Read(page, buffer, &size);
            if (lastNfcError != MFRC522::STATUS_OK) return false;
            for (byte i = 0; i < 16; i++) {
                if (buffer[i] == 0) return true;
                output += (char)buffer[i];
            }
        }
        return true;
    } else {
        if (!authenticateSector(4)) return false;
        for (byte block = 4; block <= 5; block++) {
            byte size = sizeof(buffer);
            lastNfcError = mfrc522.MIFARE_Read(block, buffer, &size);
            if (lastNfcError != MFRC522::STATUS_OK) return false;
            for (byte i = 0; i < 16; i++) {
                if (buffer[i] == 0) return true;
                output += (char)buffer[i];
            }
        }
        return true;
    }
}

inline bool writePayloadInternal(const String &payload) {
    if (isNTAG()) {
        byte buffer[4];
        int len = payload.length() + 1;
        for (int i = 0; i < len; i += 4) {
            byte page = 4 + (i / 4);
            for (byte b = 0; b < 4; b++) {
                buffer[b] = (i + b < payload.length()) ? (byte)payload[i + b] : 0;
            }
            lastNfcError = mfrc522.MIFARE_Ultralight_Write(page, buffer, 4);
            if (lastNfcError != MFRC522::STATUS_OK) return false;
            delay(15);
        }
        return true;
    } else {
        if (!authenticateSector(4)) return false;
        byte buffer[16];
        for (int blk = 0; blk < 2; blk++) {
            for (byte b = 0; b < 16; b++) {
                int idx = (blk * 16) + b;
                buffer[b] = (idx < payload.length()) ? (byte)payload[idx] : 0;
            }
            lastNfcError = mfrc522.MIFARE_Write(4 + blk, buffer, 16);
            if (lastNfcError != MFRC522::STATUS_OK) return false;
            delay(15);
        }
        return true;
    }
}

inline bool eraseTagInternal() {
    if (isNTAG()) {
        byte pageBuf[4] = {0, 0, 0, 0};
        for (byte page = 4; page <= 8; page++) {
            lastNfcError = mfrc522.MIFARE_Ultralight_Write(page, pageBuf, 4);
            if (lastNfcError != MFRC522::STATUS_OK) return false;
            delay(15);
        }
        return true;
    } else {
        if (!authenticateSector(4)) return false;
        byte zeroBuf[16] = {0};
        for (byte blk = 4; blk <= 5; blk++) {
            lastNfcError = mfrc522.MIFARE_Write(blk, zeroBuf, 16);
            if (lastNfcError != MFRC522::STATUS_OK) return false;
            delay(15);
        }
        return true;
    }
}

inline bool writePayload(const String &payload, int maxAttempts = 5) {
    for (int attempt = 0; attempt < maxAttempts; attempt++) {
        if (attempt > 0) {
            delay(40);
            selectTag();
        }
        if (writePayloadInternal(payload)) {
            return true;
        }
    }
    return false;
}

inline bool eraseTag(int maxAttempts = 5) {
    for (int attempt = 0; attempt < maxAttempts; attempt++) {
        if (attempt > 0) {
            delay(40);
            selectTag();
        }
        if (eraseTagInternal()) {
            return true;
        }
    }
    return false;
}
