// LVGL-Demo mit GT911-Touch für das ESP32-4848S040C (480x480, ST7701S, RGB-Interface)
// Zeigt einen Titel, einen Button mit Klickzähler, einen Schieberegler und die
// zuletzt berührte Touch-Koordinate.

#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include <lvgl.h>

#include "gt911.h"

// ---- Pins des Boards -------------------------------------------------------
#define GFX_BL 38      // Hintergrundbeleuchtung
#define TOUCH_SDA 19   // GT911 I2C
#define TOUCH_SCL 45

static const uint16_t SCREEN_W = 480;
static const uint16_t SCREEN_H = 480;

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
    SCREEN_W, SCREEN_H, rgbpanel, 0 /* rotation */, true /* auto_flush */,
    bus, GFX_NOT_DEFINED /* RST */,
    st7701_type9_init_operations, sizeof(st7701_type9_init_operations));

GT911 touch;

// ---- LVGL-Anbindung --------------------------------------------------------
static lv_disp_draw_buf_t drawBuf;
static lv_disp_drv_t dispDrv;
static lv_indev_drv_t indevDrv;

static lv_obj_t *countLabel;
static lv_obj_t *touchLabel;
static uint32_t clickCount = 0;

static void flushCb(lv_disp_drv_t *drv, const lv_area_t *area, lv_color_t *pixels) {
  const uint32_t w = area->x2 - area->x1 + 1;
  const uint32_t h = area->y2 - area->y1 + 1;
  gfx->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)&pixels->full, w, h);
  lv_disp_flush_ready(drv);
}

static void touchReadCb(lv_indev_drv_t *drv, lv_indev_data_t *data) {
  uint16_t x, y;
  if (touch.read(x, y)) {
    // Auf Panelgröße begrenzen, falls der GT911 anders konfiguriert ist
    if (x >= SCREEN_W) x = SCREEN_W - 1;
    if (y >= SCREEN_H) y = SCREEN_H - 1;
    data->point.x = x;
    data->point.y = y;
    data->state = LV_INDEV_STATE_PR;
    lv_label_set_text_fmt(touchLabel, "Touch: x=%u  y=%u", x, y);
  } else {
    data->state = LV_INDEV_STATE_REL;
  }
}

// ---- Demo-Oberfläche -------------------------------------------------------
static void buttonEvent(lv_event_t *e) {
  if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
    clickCount++;
    lv_label_set_text_fmt(countLabel, "Geklickt: %lu", (unsigned long)clickCount);
    Serial.printf("Button geklickt (%lu)\n", (unsigned long)clickCount);
  }
}

static void sliderEvent(lv_event_t *e) {
  lv_obj_t *slider = lv_event_get_target(e);
  lv_obj_t *label = (lv_obj_t *)lv_event_get_user_data(e);
  lv_label_set_text_fmt(label, "Regler: %d %%", (int)lv_slider_get_value(slider));
}

static void buildUi() {
  lv_obj_t *scr = lv_scr_act();
  lv_obj_set_style_bg_color(scr, lv_color_hex(0x102040), 0);

  lv_obj_t *title = lv_label_create(scr);
  lv_obj_set_style_text_font(title, &lv_font_montserrat_28, 0);
  lv_obj_set_style_text_color(title, lv_color_white(), 0);
  lv_label_set_text(title, "Hallo Sascha!");
  lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 30);

  lv_obj_t *btn = lv_btn_create(scr);
  lv_obj_set_size(btn, 240, 90);
  lv_obj_align(btn, LV_ALIGN_CENTER, 0, -60);
  lv_obj_add_event_cb(btn, buttonEvent, LV_EVENT_CLICKED, nullptr);

  lv_obj_t *btnLabel = lv_label_create(btn);
  lv_obj_set_style_text_font(btnLabel, &lv_font_montserrat_28, 0);
  lv_label_set_text(btnLabel, "Klick mich");
  lv_obj_center(btnLabel);

  countLabel = lv_label_create(scr);
  lv_obj_set_style_text_color(countLabel, lv_color_white(), 0);
  lv_label_set_text(countLabel, "Geklickt: 0");
  lv_obj_align_to(countLabel, btn, LV_ALIGN_OUT_BOTTOM_MID, 0, 20);

  lv_obj_t *sliderLabel = lv_label_create(scr);
  lv_obj_set_style_text_color(sliderLabel, lv_color_white(), 0);
  lv_label_set_text(sliderLabel, "Regler: 50 %");
  lv_obj_align(sliderLabel, LV_ALIGN_CENTER, 0, 90);

  lv_obj_t *slider = lv_slider_create(scr);
  lv_obj_set_width(slider, 360);
  lv_slider_set_value(slider, 50, LV_ANIM_OFF);
  lv_obj_align(slider, LV_ALIGN_CENTER, 0, 130);
  lv_obj_add_event_cb(slider, sliderEvent, LV_EVENT_VALUE_CHANGED, sliderLabel);

  touchLabel = lv_label_create(scr);
  lv_obj_set_style_text_font(touchLabel, &lv_font_montserrat_14, 0);
  lv_obj_set_style_text_color(touchLabel, lv_color_hex(0xFFD000), 0);
  lv_label_set_text(touchLabel, "Touch: -");
  lv_obj_align(touchLabel, LV_ALIGN_BOTTOM_MID, 0, -20);
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("ESP32-4848S040C LVGL-Demo startet");

  if (!gfx->begin()) {
    Serial.println("gfx->begin() fehlgeschlagen!");
  }
  gfx->fillScreen(BLACK);
  pinMode(GFX_BL, OUTPUT);
  digitalWrite(GFX_BL, HIGH);  // Hintergrundbeleuchtung an

  if (touch.begin(TOUCH_SDA, TOUCH_SCL)) {
    Serial.printf("GT911 gefunden auf 0x%02X, Produkt-ID \"%s\"\n", touch.address(), touch.productId());
  } else {
    Serial.println("GT911 nicht gefunden! (SDA 19 / SCL 45 prüfen)");
  }

  lv_init();

  // Zeichenpuffer: 1/10 des Bildschirms, bevorzugt im internen RAM (schneller),
  // sonst im PSRAM
  const size_t bufPixels = SCREEN_W * SCREEN_H / 10;
  lv_color_t *buf = (lv_color_t *)heap_caps_malloc(bufPixels * sizeof(lv_color_t),
                                                    MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (!buf) {
    buf = (lv_color_t *)heap_caps_malloc(bufPixels * sizeof(lv_color_t), MALLOC_CAP_SPIRAM);
  }
  if (!buf) {
    Serial.println("Kein Speicher für den LVGL-Puffer!");
    while (true) delay(1000);
  }
  lv_disp_draw_buf_init(&drawBuf, buf, nullptr, bufPixels);

  lv_disp_drv_init(&dispDrv);
  dispDrv.hor_res = SCREEN_W;
  dispDrv.ver_res = SCREEN_H;
  dispDrv.flush_cb = flushCb;
  dispDrv.draw_buf = &drawBuf;
  lv_disp_drv_register(&dispDrv);

  lv_indev_drv_init(&indevDrv);
  indevDrv.type = LV_INDEV_TYPE_POINTER;
  indevDrv.read_cb = touchReadCb;
  lv_indev_drv_register(&indevDrv);

  buildUi();
  Serial.println("Oberfläche bereit");
}

void loop() {
  lv_timer_handler();
  delay(5);
}
