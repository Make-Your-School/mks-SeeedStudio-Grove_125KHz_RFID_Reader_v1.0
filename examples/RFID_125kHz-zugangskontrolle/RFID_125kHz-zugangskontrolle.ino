// Beispiel für eine Zugangskontrolle mit RFID Karten.
// für eine Anleitung schaue in die readme.md Datei.
// Bauteil: mks-SeeedStudio-Grove_125KHz_RFID_Reader_v1.0

/*
  RFID_125kHz-zugangskontrolle

  based on https://github.com/MakeYourSchool/52-RFID-Leser
  and https://www.youtube.com/watch?v=dJXTgtIMUPw

  modified on 16 Dec 2025
  by klemens wohlfarth, added comments

  modified on 26 Dec 2026
  by klemens wohlfarth, renamed variables + split reading and checking into separate functions
*/

#include <SoftwareSerial.h>

// auf diesem Pin empfängt der Arduino Daten vom RFID Leser
const int rxPin = 2;
// auf diesem Pin sendet der Arduino Daten an den RFID Leser
const int txPin = 3;
// ID unserer Zugangskarte (12 Zeichen)
const char zugangsKarteID[] = "0113E8B0CE84";

// eine zweite Serielle Verbindung - zum RFID Leser
SoftwareSerial rfidSerial(rxPin, txPin);

// eine Karten ID hat 12 Zeichen. dazu kommt die Ende-Markierung '\0'
const int idLaenge = 12;
// in kartenIDZwischenspeicher speichern wir die ID der aktuell angelegten Karte
char kartenIDZwischenspeicher[idLaenge + 1];
// Anzahl der bisher empfangenen Zeichen
int zeichenGelesen = 0;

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
    Serial.println("RFID_125kHz-zugangskontrolle.ino");

    // die Geschwindigkeit des RFID Lesers
    rfidSerial.begin(9600);
}

void loop() {
    bool karteFertigGelesen = leseKarte();

    if(karteFertigGelesen) {

        // Karte zu Ende gelesen
        Serial.print("Karte: ");
        Serial.println(kartenIDZwischenspeicher);

        bool istKorrekteKarte = pruefeKarte();

        if (istKorrekteKarte) {
            // korrekte Karte angelegt
            Serial.println("Zugang erlaubt");
        } else {
            // falsche Karte angelegt
            Serial.println("Zugang verweigert");
        }

    }
}

// gibt true zurück, wenn eine Karte komplett gelesen wurde
bool leseKarte() {
    // gibt es nichts zu lesen, sind wir fertig
    if (rfidSerial.available() == 0) {
        return false;
    }
    char zeichen = rfidSerial.read();

    if (zeichen == 0x02) {
        // das Zeichen 0x02 markiert den Start der Karten ID
        zeichenGelesen = 0;
    } else if (zeichen == 0x03) {
        // das Zeichen 0x03 markiert das Ende der Karten ID.
        // mit '\0' wird daraus ein Text
        kartenIDZwischenspeicher[zeichenGelesen] = '\0';
        zeichenGelesen = 0;
        return true;
    } else if (zeichenGelesen < idLaenge) {
        // alle anderen Zeichen sind Teil der Karten ID
        kartenIDZwischenspeicher[zeichenGelesen] = zeichen;
        zeichenGelesen++;
    }
    return false;
}

// vergleiche die Karte mit unserer ZugangskarteID
// gibt true zurück, wenn die ZugangskarteID mit der ID der
// angehalten Karte (kartenIDZwischenspeicher) übereinstimmt,
// sonst false
bool pruefeKarte() {
    // strcmp vergleicht zwei Texte. 0 bedeutet: sie sind gleich
    return strcmp(kartenIDZwischenspeicher, zugangsKarteID) == 0;
}
