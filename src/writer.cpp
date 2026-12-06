#include "hardware.h"
#include "storage.h"
#include "io.h"

void setup() {
    Serial.begin(115200);
    delay(5000);
    initNFC();
}

void loop() {
    Serial.println("Select an option:");
    Serial.println("1. Write battery");
    Serial.println("2. Erase tag");
    Serial.print("Choice: ");

    String choice = readLine();

    if (choice == "1") {
        Serial.print("Enter battery name: ");
        String batteryName = readLine();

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

        if (writePayload(payload)) {
            Serial.printf(
                "Wrote %s to %s\n\n",
                batteryName.c_str(),
                uid.c_str()
            );
        } else {
            Serial.printf(
                "Failed writing %s to %s (%s)\n\n", 
                batteryName.c_str(),
                uid.c_str(),
                mfrc522.GetStatusCodeName(lastNfcError)
            );
        }
    } 
    else if (choice == "2") {
        Serial.println("Hold tag to erase...");

        while (!selectTag()) {
            delay(50);
        }

        String uid = formatUID(&(mfrc522.uid));

        if (eraseTag()) {
            Serial.printf("Erased tag %s\n\n", uid.c_str());
        } else {
            Serial.printf(
                "Failed erasing tag %s (%s)\n\n", 
                uid.c_str(),
                mfrc522.GetStatusCodeName(lastNfcError)
            );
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
