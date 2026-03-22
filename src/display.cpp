#include "display.h"
#include "pins.h"
#include "config.h"
#include <Arduino.h>

TFT_eSPI tft = TFT_eSPI();

void dispInit() {
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  ledcSetup(0, 5000, 8);
  ledcAttachPin(TFT_BL, 0);
  ledcWrite(0, 200);
}

void dispBright(uint8_t pct) {
  ledcWrite(0, map(pct, 0, 100, 0, 255));
}

void drawTopBar(const char* title) {
  Theme& t = gConfig.theme;
  tft.fillRect(0, 0, TFT_HEIGHT, t.itemH + 4, c(t.bar));
  tft.setTextColor(c(t.text), c(t.bar));
  tft.setTextSize(1);
  tft.setCursor(6, 4);
  tft.print(title);
}

void drawFooter(const char* l, const char* m, const char* r) {
  Theme& t = gConfig.theme;
  int y = TFT_WIDTH - 14;
  tft.fillRect(0, y, TFT_HEIGHT, 14, c(t.footer));
  tft.setTextColor(c(t.accent), c(t.footer));
  tft.setTextSize(1);
  tft.setCursor(4, y + 3);   tft.print(l);
  tft.setCursor(TFT_HEIGHT/2 - 8, y + 3); tft.print(m);
  tft.setCursor(TFT_HEIGHT - 24, y + 3);  tft.print(r);
}

void drawMenuCursor(int y, int h, bool selected) {
  Theme& t = gConfig.theme;
  if (selected) {
    tft.fillRect(0, y, TFT_HEIGHT, h, c(t.sel));
    tft.fillRect(0, y, 3, h, c(t.accent));
  }
}

void bootAnim() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  // Progress bar boot
  int bw = 120, bh = 6, bx = (TFT_HEIGHT - bw) / 2, by = TFT_WIDTH / 2 + 20;
  tft.setTextColor(c(t.accent));
  tft.setTextSize(2);
  int tw = strlen(t.fwName) * 12;
  tft.setCursor((TFT_HEIGHT - tw) / 2, TFT_WIDTH / 2 - 16);
  tft.print(t.fwName);
  tft.setTextSize(1);
  tft.setTextColor(c(t.text2));
  tft.setCursor((TFT_HEIGHT - 84) / 2, TFT_WIDTH / 2 + 4);
  tft.print("T-Embed CC1101");
  tft.drawRect(bx, by, bw, bh, c(t.accent));
  for (int i = 0; i <= bw - 2; i += 4) {
    tft.fillRect(bx + 1, by + 1, i, bh - 2, c(t.accent));
    delay(12);
  }
  delay(400);
  tft.fillScreen(c(t.bg));
}

void drawStatusBar() {
  // Called from top bar — could show WiFi/BLE icons
}
