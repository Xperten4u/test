// Testbild für das ESP32-4848S040C (480x480, ST7701S, RGB-Interface)
// Zeigt Farbbalken, einen Farbverlauf, einen Rahmen und Text.

#include <Arduino.h>
#include <Arduino_GFX_Library.h>

// ---- Pins des Boards -------------------------------------------------------
#define GFX_BL 38  // Hintergrundbeleuchtung

// 3-Wire-SPI, nur zum Initialisieren des ST7701S
Arduino_DataBus *bus = new Arduino_SWSPI(
    GFX_NOT_DEFINED /* DC */, 39 /* CS */,
    48 /* SCK */, 47 /* MOSI */, GFX_NOT_DEFINED /* MISO */);

// 16-Bit-RGB-Parallelinterface (RGB565) plus Timings
Arduino_ESP32RGBPanel *rgbpanel = new Arduino_ESP32RGBPanel(
    18 /* DE */, 17 /* VSYNC */, 16 /* HSYNC */, 21 /* PCLK */,
    11 /* R0 */, 12 /* R1 */, 13 /* R2 */, 14 /* R3 */, 0 /* R4 */,
    8 /* G0 */, 20 /* G1 */, 3 /* G2 */, 46 /* G3 */, 9 /* G4 */, 10 /* G5 */,
    4 /* B0 */, 5 /* B1 */, 6 /* B2 */, 7 /* B3 */, 15 /* B4 */,
    1 /* hsync_polarity */, 10 /* hsync_front_porch */, 8 /* hsync_pulse_width */, 50 /* hsync_back_porch */,
    1 /* vsync_polarity */, 10 /* vsync_front_porch */, 8 /* vsync_pulse_width */, 20 /* vsync_back_porch */);

Arduino_RGB_Display *gfx = new Arduino_RGB_Display(
    480 /* width */, 480 /* height */, rgbpanel, 0 /* rotation */, true /* auto_flush */,
    bus, GFX_NOT_DEFINED /* RST */,
    st7701_type9_init_operations, sizeof(st7701_type9_init_operations));

// ---- Testbild --------------------------------------------------------------
static void drawTestPattern() {
  const int16_t w = gfx->width();
  const int16_t h = gfx->height();

  // 8 Farbbalken in der oberen Hälfte
  const uint16_t bars[] = {WHITE, YELLOW, CYAN, GREEN, MAGENTA, RED, BLUE, BLACK};
  const int16_t barW = w / 8;
  const int16_t barH = h / 2;
  for (int i = 0; i < 8; i++) {
    gfx->fillRect(i * barW, 0, barW, barH, bars[i]);
  }

  // Graustufen-Verlauf darunter
  const int16_t gradY = barH;
  const int16_t gradH = 60;
  for (int16_t x = 0; x < w; x++) {
    uint8_t v = (uint32_t)x * 255 / (w - 1);
    gfx->drawFastVLine(x, gradY, gradH, gfx->color565(v, v, v));
  }

  // Unterer Bereich: dunkelblau mit Text
  const int16_t textY = gradY + gradH;
  gfx->fillRect(0, textY, w, h - textY, gfx->color565(0, 0, 64));

  // Rahmen am Bildschirmrand (zeigt, ob das Bild komplett sichtbar ist)
  gfx->drawRect(0, 0, w, h, RED);
  gfx->drawRect(1, 1, w - 2, h - 2, RED);

  gfx->setTextColor(WHITE);
  gfx->setTextSize(4);
  gfx->setCursor(20, textY + 20);
  gfx->println("Hallo Sascha!");

  gfx->setTextSize(2);
  gfx->setCursor(20, textY + 70);
  gfx->println("ESP32-4848S040C laeuft");
  gfx->setCursor(20, textY + 95);
  gfx->printf("480 x 480, ST7701S");
  gfx->setCursor(20, textY + 120);
  gfx->printf("PSRAM: %u KB frei", (unsigned)(ESP.getFreePsram() / 1024));
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("ESP32-4848S040C Testbild startet");

  if (!gfx->begin()) {
    Serial.println("gfx->begin() fehlgeschlagen!");
  }
  gfx->fillScreen(BLACK);

  pinMode(GFX_BL, OUTPUT);
  digitalWrite(GFX_BL, HIGH);  // Hintergrundbeleuchtung an

  drawTestPattern();
  Serial.printf("Fertig. PSRAM gesamt: %u KB\n", (unsigned)(ESP.getPsramSize() / 1024));
}

void loop() {
  // Kleiner Lebenszeichen-Zähler unten rechts
  static uint32_t n = 0;
  gfx->fillRect(380, 440, 90, 24, gfx->color565(0, 0, 64));
  gfx->setTextSize(2);
  gfx->setTextColor(YELLOW);
  gfx->setCursor(380, 444);
  gfx->printf("%lu", (unsigned long)n++);
  delay(1000);
}
