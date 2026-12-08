// minimal Beispiel um Daten vom RFID Reader zu empfangen.
// für eine Anleitung schaue in die readme.md Datei.

#include <SoftwareSerial.h>

SoftwareSerial RFID(2, 3);
// Zwischenspeicher für die empfangenen Daten
unsigned char buffer[64];
// Anzahl der Zeichen im Zwischenspeicher
int count = 0;

void setup() {
    RFID.begin(9600);

    Serial.begin(115200);
    delay(100);
    Serial.flush();
    Serial.println("RFID Reader - Los geht's");
}

void loop() {
    // wenn Daten vom RFID Leser ankommen..
    if (RFID.available()) {
        // lese alle Daten in den Zwischenspeicher
        while (RFID.available()) {
            buffer[count++] = RFID.read();
            if (count == 64)
                break;
        }
        // sende den Zwischenspeicher an den Computer
        Serial.write(buffer, count);
        // leere den Zwischenspeicher
        clearBufferArray();
        // und beginne wieder von vorne zu zählen
        count = 0;
    }
    // wenn Daten vom Computer ankommen..
    if (Serial.available()) {
        // ..sende sie an den RFID Leser
        RFID.write(Serial.read());
    }
}

void clearBufferArray() {
    // leert den Zwischenspeicher
    // setze jede Stelle auf NULL
    for (int i = 0; i < count; i++) {
        buffer[i] = NULL;
    }
}
