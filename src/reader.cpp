#include "hardware.h"
#include "storage.h"
#include "io.h"

void setup() {
    Serial.begin(115200);
    delay(5000);
    initNFC();
    Serial.println("Ready to scan.");
}

void loop() {
    if (!selectTag()) {
        delay(50);
        return;
    }

    String uid = formatUID(&(mfrc522.uid));
    String payload = "";

    if (readPayload(payload) && payload.length() > 0) {
        JsonDocument doc;
        DeserializationError err = deserializeJson(doc, payload);

        if (!err && doc["name"].is<const char*>()) {
            Serial.printf("UID: %s | Name: %s\n", uid.c_str(), doc["name"].as<const char*>());
        } else {
            Serial.printf("UID: %s | Data: %s\n", uid.c_str(), payload.c_str());
        }
    } else {
        Serial.printf("UID: %s | Empty\n", uid.c_str());
    }

    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
    delay(1500);
}
