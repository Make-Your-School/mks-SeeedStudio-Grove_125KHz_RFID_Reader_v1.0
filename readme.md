---
title: 'RFID-Leser'
date: '2018-10-01T14:44:10.000Z'
tags:
    - 'sensor'
coverImage: '52_rfid_leser.avif'
material_number: '52'
material_type: 'sensor'
material_short_descr: 'Seeed Studio Grove – 125KHz RFID Reader'
manufacture: 'Seeed Studio'
manufacture_url: 'https://www.seeedstudio.com/'
repo_name: 'SeeedStudio-Grove_125KHz_RFID_Reader_v1.0'
repo_prefix: 'mks'
repo_manufacture: 'SeeedStudio'
repo_part: 'Grove_125KHz_RFID_Reader_v1.0'
product_url: 'https://wiki.seeedstudio.com/Grove-125KHz_RFID_Reader/'
clone_url: 'https://github.com/Make-Your-School/mks-SeeedStudio-Grove_125KHz_RFID_Reader_v1.0.git'
embedded_example_file: 'examples/RFID_125kHz-minimal/RFID_125kHz-minimal.ino'
status: 'active'
difficulty: 'advanced'
---

# RFID-Leser

![RFID-Leser](./52_rfid_leser.avif)

## Beschreibung

Mit einem RFID-Leser kann dein Hack Karten oder Schlüsselanhänger erkennen, ohne dass du sie einstecken musst. Du hältst sie einfach nah an den Leser.

Zu RFID gehören zwei Teile:
- Der [Transponder](/part/mks-generic-RFID_Tag_125KHz/): Zum Beispiel in Form einer Karte oder eines Anhängers. Jeder Transponder hat eine eigene Nummer.
- Das Lesegerät: Es liest diese Nummer, sobald der Transponder nah genug ist.

## Wofür kann man das benutzen?

RFID hilft zum Beispiel dabei, Kleidung in Geschäften oder Tiere wiederzuerkennen.

Du könntest damit auch ein Türschloss bauen, das sich mit einer Karte statt mit einem Schlüssel öffnet. Du kannst entscheiden, welche Karten die Tür öffnen können und welche gesperrt sind.

Schaue dir die Beispiele weiter unten an. Dort sind verschiedene Szenarien hinterlegt.

## Video

@[youtube](https://www.youtube.com/watch?v=dJXTgtIMUPw)

## Beispiele

!!!show-examples:./examples/

## Anleitung

Den Leser schließt du am besten über das [Grove Shield](/part/mks-SeeedStudio-Grove_Base_Shield_V2/) an einen Arduino an. Wenn du einen Transponder an den Leser hältst, überträgt der Leser die Nummer des Transponders an den Arduino.

### So geht's mit dem Arduino

1. Stecke das Grove Shield auf den Arduino.
2. Verbinde den Leser mit dem Shield. Welchen Steckplatz du brauchst, steht im Beispiel-Code (oft ist es D2).
3. Verbinde den Arduino mit dem Computer und lade den Beispiel-Code hoch.
4. Halte eine Karte an die Antenne. Das Lesegerät sollte nun rot blinken.

### Es klappt nicht?
- Ist die Karte nah genug? Probiere einen Abstand von etwa 2,5 bis 4 cm.
- Ist es eine 125-kHz-Karte? Andere Karten erkennt der Leser nicht.
- Stecken alle Kabel fest und im richtigen Steckplatz?
- Stelle den Schalter am Shield auf 5V.
- Prüfe am RFID-Leser die kleine Steckbrücke ("Jumper"). Sie muss auf U (für UART) stehen, nicht auf W.
- Ist die Antenne am Leser angeschlossen?
- Stecke den Leser nicht in den Anschluss „UART“, sondern z.B. in D2. Den UART-Anschluss braucht der Arduino schon, um Programme vom Computer zu empfangen.

## Technische Daten (für Profis)

- Signaleingang: 5V
- Betriebsspannung: 5V
- Ausleseabstand (maximal): 70mm
- TTL Output 9600 baudrate, 8 data bits, 1 stop bit, and no verify bit
- Wiegand Output 26 bits Wiegand format, 1 even verify bit, 24 data bits, and 1 odd verify bit
- Chip [`RDM630`](http://www.datarfid.com/product/showproduct.php?id=14) ([Datenblatt](https://github.com/SeeedDocument/125Khz_RFID_module-UART/blob/master/res/RDM630-Spec.pdf))
- Lesbare Kartentypen:  EM4100, TK4200, EM4200

## Siehe auch

- [Seeed Studio Wiki – RFID Reader](https://wiki.seeedstudio.com/Grove-125KHz_RFID_Reader/)

## Projektbeispiele

- [Hackster – Haus-Sicherheitssystem](https://www.hackster.io/ArduinoBasics/arduino-based-security-project-using-cayenne-eb379b)

## Weiterführende Hintergrundinformationen

- [UART – Wikipedia Artikel](https://de.wikipedia.org/wiki/Universal_Asynchronous_Receiver_Transmitter)
- [RFID – Wikipedia Artikel](https://de.wikipedia.org/wiki/RFID)
