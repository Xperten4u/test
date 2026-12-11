// Minimale LVGL-8.3-Konfiguration für das ESP32-4848S040C
// Nur die Werte, die vom Standard abweichen. Alles andere nimmt LVGL aus lv_conf_internal.h.
#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

// Farbe: RGB565 wie das Panel, ohne Byte-Tausch (Arduino_GFX erwartet native Reihenfolge)
#define LV_COLOR_DEPTH 16
#define LV_COLOR_16_SWAP 0

// Speicher: LVGL-Heap aus dem normalen malloc (nutzt bei Bedarf PSRAM)
#define LV_MEM_CUSTOM 1
#define LV_MEM_CUSTOM_INCLUDE <stdlib.h>
#define LV_MEM_CUSTOM_ALLOC malloc
#define LV_MEM_CUSTOM_FREE free
#define LV_MEM_CUSTOM_REALLOC realloc

// Zeitbasis über millis()
#define LV_TICK_CUSTOM 1
#define LV_TICK_CUSTOM_INCLUDE "Arduino.h"
#define LV_TICK_CUSTOM_SYS_TIME_EXPR (millis())

#define LV_DISP_DEF_REFR_PERIOD 20
#define LV_INDEV_DEF_READ_PERIOD 20
#define LV_DPI_DEF 130

// Log über Serial (nur Warnungen)
#define LV_USE_LOG 1
#define LV_LOG_LEVEL LV_LOG_LEVEL_WARN
#define LV_LOG_PRINTF 1

// Schriften
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_28 1
#define LV_FONT_DEFAULT &lv_font_montserrat_20

// Keine Demos/Beispiele mitbauen
#define LV_BUILD_EXAMPLES 0

#endif  // LV_CONF_H
