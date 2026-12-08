// minimal Beispiel um Daten vom RFID Reader zu empfangen.
// für eine Anleitung schaue in die readme.md Datei.

#include <SoftwareSerial.h>

// auf diesem Pin empfängt der Arduino Daten vom RFID Leser
const int rxPin = 2;
// auf diesem Pin sendet der Arduino Daten an den RFID Leser
const int txPin = 3;
// Größe des Zwischenspeichers
const int speicherGroesse = 64;

// eine zweite Serielle Verbindung - zum RFID Leser
SoftwareSerial rfidSerial(rxPin, txPin);

// Zwischenspeicher für die empfangenen Daten
unsigned char speicher[speicherGroesse];
// Anzahl der Zeichen im Zwischenspeicher
int anzahl = 0;

void setup() {
    delay(500);
    Serial.begin(115200);
    unsigned long startZeit = millis();
    while ((!Serial) && ((millis() - startZeit) < 6000)) {
        // warte bis der computer sich mit dem Arduino Seriell verbunden hat.
        // oder mache nach über 6s warten ohne Verbindung weiter.
        1;
    }
    delay(500);
    Serial.println("Grove_125KHz_RFID_Reader_v1.0_minimal.ino");

    // die Geschwindigkeit des RFID Lesers
    rfidSerial.begin(9600);
}

void loop() {
    // wenn Daten vom RFID Leser ankommen..
    if (rfidSerial.available()) {
        // lese alle Daten in den Zwischenspeicher
        while (rfidSerial.available() && anzahl < speicherGroesse) {
            speicher[anzahl] = rfidSerial.read();
            anzahl = anzahl + 1;
        }
        // sende den Zwischenspeicher an den Computer
        Serial.write(speicher, anzahl);
        // der Zwischenspeicher ist wieder leer
        anzahl = 0;
    }
    // wenn Daten vom Computer ankommen..
    if (Serial.available()) {
        // ..sende sie an den RFID Leser
        rfidSerial.write(Serial.read());
    }
}
