# ESP32-Matrixuhr

Eine Digitaluhr aus einem ESP32 und einer roten 32×8-LED-Matrix. Der ESP32 verbindet sich beim Einschalten mit dem WLAN, holt die aktuelle Uhrzeit per NTP und zeigt sie im 24-Stunden-Format `HH:MM` an. Nach dem Aufspielen reicht zur Stromversorgung ein USB-Netzteil.

## Funktionen

- Zeitabgleich beim Verbinden mit dem WLAN und danach stündlich.
- Automatische Sommer- und Winterzeit für die Zeitzone `Europe/Berlin`.
- Bei einem vorübergehenden WLAN-Ausfall läuft die Uhr mit der zuletzt abgeglichenen Zeit weiter. Der ESP32 versucht, sich erneut zu verbinden.
- Bis nach dem Start eine Uhrzeit vorliegt, steht `--:--` auf der Anzeige.

## Teile und Verkabelung

- Ein klassischer ESP32, getestet mit einem ESP32-D0WDQ6
- Ein 32×8-FC-16-Modul mit vier MAX7219-Treibern
- Ein USB-Kabel und eine 5-V-Stromversorgung
- Anschlusskabel und ein Pegelwandler wie der 74AHCT125 für die drei Signalleitungen

Die Kabel kommen an die `IN`-Seite der Matrix.

| Matrix | Verbindung |
| --- | --- |
| `VCC` | 5 V |
| `GND` | Gemeinsame Masse von Versorgung und ESP32 |
| `DIN` | `GPIO23` über den Pegelwandler |
| `CLK` | `GPIO18` über den Pegelwandler |
| `CS` / `LOAD` | `GPIO5` über den Pegelwandler |

Der ESP32 schaltet seine GPIOs mit 3,3 V. Der MAX7219 spezifiziert bei 5 V Versorgung mindestens 3,5 V für ein High-Signal am Eingang. Ein 5-V-versorgter 74AHCT125 setzt die drei Signale von 3,3 V auf 5 V um. [MAX7219-Datenblatt](https://www.analog.com/media/en/technical-documentation/data-sheets/MAX7219-MAX7221.pdf) · [74AHCT125-Datenblatt](https://www.ti.com/lit/ds/symlink/sn74ahct125.pdf)

## Installation

1. Installiere in der Arduino IDE über die Boardverwaltung `esp32` von Espressif Systems. [Arduino-ESP32-Installation](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html)
2. Installiere `MD_MAX72XX` über die Bibliotheksverwaltung. [MD_MAX72XX](https://github.com/MajicDesigns/MD_MAX72XX)
3. Kopiere `MatrixUhr/WlanDaten.example.h` nach `MatrixUhr/WlanDaten.h`. Trage den WLAN-Namen bei `WifiSsid` und das Passwort bei `WifiPassword` jeweils zwischen die Anführungszeichen ein. Ein klassischer ESP32 braucht ein 2,4-GHz-WLAN.
4. Öffne `MatrixUhr/MatrixUhr.ino` und schließe den ESP32 mit einem USB-Datenkabel an. Wähle **ESP32 Dev Module** und den seriellen Port. Unter Linux kann der Port zum Beispiel `/dev/ttyUSB0` heißen.
5. Lade den Sketch über die Arduino IDE hoch. Im seriellen Monitor mit `115200` Baud kannst du die WLAN-Verbindung und die erste abgeglichene Uhrzeit sehen.

Der Sketch wurde mit Arduino-ESP32 3.3.13 und MD_MAX72XX 3.5.1 kompiliert. Für den Abgleich braucht das WLAN Zugriff auf einen der Zeitserver `pool.ntp.org` oder `time.cloudflare.com`.

## Einstellungen ändern

| Einstellung | Datei und Wert |
| --- | --- |
| WLAN wechseln | `MatrixUhr/WlanDaten.h` bearbeiten und den Sketch erneut hochladen |
| Anzeige heller oder dunkler stellen | `Brightness` in `MatrixUhr/MatrixUhr.ino` zwischen `0` und `15` setzen |
| Andere Zeitzone einstellen | `TimeZone` in `MatrixUhr/MatrixUhr.ino` auf die passende POSIX-Zeitzonenregel setzen |

Beim Teilen des Projekts gehört nur die leere `WlanDaten.example.h` ins Repository. Git ignoriert die persönliche `WlanDaten.h`. Beim Hochladen im Browser wählst du die Dateien selbst aus.

## Fehlersuche

- **Die Anzeige bleibt bei `--:--`.** Prüfe, ob das WLAN erreichbar ist und der ESP32 einen Zeitserver erreichen kann. Im seriellen Monitor siehst du, ob die WLAN-Verbindung zustande kommt.
- **Die Anzeige reagiert nicht.** Prüfe die `IN`-Seite, die gemeinsame Masse und die drei Signalkabel. Der Sketch verwendet `GPIO5` für `CS`.
- **Der ESP32 erscheint in der Arduino IDE nicht als Port.** Prüfe das USB-Datenkabel und wähle den angezeigten seriellen Port unter **Werkzeuge → Port**.

## Lizenz und Beiträge

Der Sketch und die Dokumentation in diesem Repository stehen unter der [MIT-Lizenz](LICENSE). Die separat installierten Abhängigkeiten Arduino-ESP32 und MD_MAX72XX werden unter ihren jeweiligen Lizenzen bereitgestellt.

OpenAI Codex unterstützte das Schreiben des Sketches, die Fehlersuche und die Dokumentation. Der Aufbau und die Uhr wurden auf echter Hardware ausprobiert.
