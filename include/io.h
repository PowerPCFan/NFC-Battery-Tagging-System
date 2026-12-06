#pragma once
#include <Arduino.h>

inline String readLine() {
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
