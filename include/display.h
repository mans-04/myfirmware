#pragma once
#include <TFT_eSPI.h>
#include "config.h"

extern TFT_eSPI tft;

// RGB888 to RGB565
inline uint16_t c(uint32_t rgb) {
  uint8_t r=(rgb>>16)&0xFF, g=(rgb>>8)&0xFF, b=rgb&0xFF;
  return ((r&0xF8)<<8)|((g&0xFC)<<3)|(b>>3);
}

void dispInit();
void dispBright(uint8_t pct);
void drawTopBar(const char* title);
void drawFooter(const char* l, const char* m, const char* r);
void drawMenuCursor(int y, int h, bool selected);
void bootAnim();
void drawStatusBar();
