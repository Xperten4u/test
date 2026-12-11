# ESP32-4848S040C – LVGL-Demo mit Touch

Minimales PlatformIO-Projekt (Arduino-Framework) für das 4"-Board **ESP32-4848S040C**
(ESP32-S3, 16 MB Flash, 8 MB OPI-PSRAM, 480x480 ST7701S-RGB-Panel).

Nach dem Flashen zeigt das Display eine kleine [LVGL](https://lvgl.io)-Oberfläche
(LVGL 8.3): einen Titel, einen Button **Klick mich** mit Klickzähler, einen Schieberegler
und unten die zuletzt berührte Touch-Koordinate. Der Touch-Controller GT911 wird per I2C
abgefragt (eigener kleiner Treiber in `src/gt911.cpp`).

Das ursprüngliche Testbild steckt in der Git-Historie (Commit vor der LVGL-Demo).

Beim Start meldet der serielle Monitor, ob der GT911 gefunden wurde, z. B.
`GT911 gefunden auf 0x5D, Produkt-ID "911"`. Wenn dort „nicht gefunden“ steht oder
Touch-Punkte gespiegelt sind, bitte die Ausgabe melden.

## Flashen per USB-C

1. **VS Code** installieren und darin die Erweiterung **PlatformIO IDE** hinzufügen
   (oder auf der Kommandozeile `pip install platformio`).
2. Repo klonen und den Ordner in VS Code öffnen:
   `git clone https://github.com/Xperten4u/test.git`
3. Board mit einem **USB-C-Datenkabel** (kein reines Ladekabel) an den PC anschließen.
   Das Board hat einen USB-Seriell-Wandler (meist CH340). Falls kein neuer COM-Port
   bzw. `/dev/ttyUSB*` erscheint, den **CH340-Treiber** installieren.
4. Bauen und flashen:
   - VS Code: unten in der Statusleiste auf den Pfeil **Upload** klicken.
   - Kommandozeile: `pio run -t upload`
   
   PlatformIO findet den Port normalerweise selbst. Sonst `upload_port = COM5`
   (bzw. `/dev/ttyUSB0`) in `platformio.ini` eintragen.
5. Serielle Ausgabe ansehen (optional): `pio device monitor` (115200 Baud).

### Wenn der Upload nicht startet

Board in den Bootloader zwingen: **BOOT**-Taste gedrückt halten, kurz **RST** drücken,
BOOT loslassen, dann erneut hochladen. Danach einmal RST drücken, damit die Firmware startet.
Falls 921600 Baud Probleme macht, in `platformio.ini` `upload_speed = 460800` setzen.

## Technische Eckdaten

| Funktion | Pins |
|---|---|
| Hintergrundbeleuchtung | GPIO 38 |
| Touch GT911 (I2C, Adresse 0x5D oder 0x14) | SDA 19, SCL 45, INT/RST nicht verbunden |
| ST7701S Init (3-Wire-SPI) | CS 39, SCK 48, SDA 47 |
| RGB Sync | DE 18, VSYNC 17, HSYNC 16, PCLK 21 |
| Rot R0–R4 | 11, 12, 13, 14, 0 |
| Grün G0–G5 | 8, 20, 3, 46, 9, 10 |
| Blau B0–B4 | 4, 5, 6, 7, 15 |

Timings: HSYNC Front/Pulse/Back 10/8/50, VSYNC 10/8/20, Init-Sequenz `st7701_type9`
aus der Bibliothek [GFX Library for Arduino](https://github.com/moononournation/Arduino_GFX) 1.4.7.

LVGL-Konfiguration: `include/lv_conf.h` (RGB565, Heap per `malloc`, Tick über `millis()`,
Schriften Montserrat 14/20/28). Die mitgelieferten Schriften enthalten keine Umlaute.
