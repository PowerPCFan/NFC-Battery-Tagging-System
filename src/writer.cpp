#include "nfc_utils.h"

void setup() {
    Serial.begin(115200);
    delay(5000);
    initNFC();
}

void loop() {
    Serial.println("Select option:");
    Serial.println("1. Write battery");
    Serial.println("2. Erase tag");
    Serial.print("Choice: ");

    String choice = readLineWithEcho();

    if (choice == "1") {
        Serial.print("Enter battery name: ");
        String batteryName = readLineWithEcho();

        if (batteryName.length() == 0) return;

        Serial.println("Hold tag to reader...");

        while (!selectTag()) {
            delay(50);
        }

        String uid = formatUID(&(mfrc522.uid));

        JsonDocument doc;
        doc["name"] = batteryName;
        String payload;
        serializeJson(doc, payload);

        if (writePayloadWithRetry(payload)) {
            Serial.printf("Wrote %s to %s\n\n", batteryName.c_str(), uid.c_str());
        } else {
            Serial.printf("Failed writing %s to %s\n\n", batteryName.c_str(), uid.c_str());
        }
    } 
    else if (choice == "2") {
        Serial.println("Hold tag to erase...");

        while (!selectTag()) {
            delay(50);
        }

        String uid = formatUID(&(mfrc522.uid));

        if (eraseTagWithRetry()) {
            Serial.printf("Erased tag %s\n\n", uid.c_str());
        } else {
            Serial.printf("Failed erasing tag %s\n\n", uid.c_str());
        }
    } 
    else {
        Serial.println("Invalid selection.\n");
        return;
    }

    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
    delay(1500);
}
