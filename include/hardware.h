#pragma once
#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 5
#define RST_PIN 22
#define SCK_PIN 18
#define MOSI_PIN 23
#define MISO_PIN 19

inline MFRC522 mfrc522(SS_PIN, RST_PIN);

inline void initNFC() {
    SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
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

inline bool isNTAG() {
    MFRC522::PICC_Type piccType = mfrc522.PICC_GetType(mfrc522.uid.sak);
    return (piccType == MFRC522::PICC_TYPE_MIFARE_UL || mfrc522.uid.size == 7 || mfrc522.uid.sak == 0x00);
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
