#include "menu.h"
#include "display.h"
#include "config.h"
#include "pins.h"
#include <Arduino.h>

#define MENU_STACK_DEPTH 8
static Menu*  menuStack[MENU_STACK_DEPTH];
static int    menuDepth = 0;
static unsigned long lastDraw = 0;
static bool   needsRedraw = true;

// Forward declare all sub-menus from modules
extern Menu wifiMenu;
extern Menu rfMenu;
extern Menu nfcMenu;
extern Menu bleMenu;
extern Menu irMenu;
extern Menu commsMenu;
extern Menu sysMenu;

// Top-level main menu items
static void goWifi()   { menuPush(&wifiMenu); }
static void goRF()     { menuPush(&rfMenu); }
static void goNFC()    { menuPush(&nfcMenu); }
static void goBLE()    { menuPush(&bleMenu); }
static void goIR()     { menuPush(&irMenu); }
static void goComms()  { menuPush(&commsMenu); }
static void goSys()    { menuPush(&sysMenu); }

static MenuItem mainItems[] = {
  {"[W]", "Wi-Fi",         goWifi},
  {"[R]", "Sub-GHz RF",    goRF},
  {"[N]", "NFC / RFID",    goNFC},
  {"[B]", "Bluetooth BLE", goBLE},
  {"[I]", "Infrared",      goIR},
  {"[C]", "Comms & Calls", goComms},
  {"[S]", "System",        goSys},
};
static Menu mainMenu = {"MyFirmware", mainItems, 7, 0, 0};

void menuInit() {
  menuDepth = 0;
  menuPush(&mainMenu);
}

void menuPush(Menu* m) {
  if (menuDepth < MENU_STACK_DEPTH) {
    m->selected = 0;
    m->scroll = 0;
    menuStack[menuDepth++] = m;
    needsRedraw = true;
  }
}

void menuPop() {
  if (menuDepth > 1) {
    menuDepth--;
    needsRedraw = true;
  }
}

Menu* menuCurrent() {
  return menuStack[menuDepth - 1];
}

void menuScroll(int delta) {
  Menu* m = menuCurrent();
  m->selected += delta;
  if (m->selected < 0) m->selected = m->count - 1;
  if (m->selected >= m->count) m->selected = 0;
  // scroll window
  int visible = (TFT_WIDTH - 40) / gConfig.theme.itemH;
  if (m->selected < m->scroll) m->scroll = m->selected;
  if (m->selected >= m->scroll + visible) m->scroll = m->selected - visible + 1;
  needsRedraw = true;
}

void menuSelect() {
  Menu* m = menuCurrent();
  if (m->selected >= 0 && m->selected < m->count) {
    if (m->items[m->selected].action) {
      m->items[m->selected].action();
      needsRedraw = true;
    }
  }
}

void menuBack() {
  menuPop();
}

void menuDraw() {
  if (!needsRedraw) return;
  needsRedraw = false;
  Theme& t = gConfig.theme;
  Menu* m = menuCurrent();
  tft.fillScreen(c(t.bg));
  drawTopBar(m->title);
  int visible = (TFT_WIDTH - 40) / t.itemH;
  int y = t.itemH + 4;
  for (int i = m->scroll; i < m->count && i < m->scroll + visible; i++) {
    bool sel = (i == m->selected);
    drawMenuCursor(y, t.itemH, sel);
    tft.setCursor(sel ? 12 : 8, y + (t.itemH - 8) / 2);
    tft.setTextSize(1);
    tft.setTextColor(sel ? c(t.text) : c(t.text2));
    tft.print(m->items[i].label);
    if (sel) {
      tft.setCursor(TFT_HEIGHT - 12, y + (t.itemH - 8) / 2);
      tft.setTextColor(c(t.accent));
      tft.print(">");
    }
    y += t.itemH;
  }
  // Scrollbar
  if (m->count > visible) {
    int sbH = TFT_WIDTH - 40;
    int thumbH = max(8, sbH * visible / m->count);
    int thumbY = (t.itemH + 4) + (sbH - thumbH) * m->scroll / max(1, m->count - visible);
    tft.fillRect(TFT_HEIGHT - 4, t.itemH + 4, 3, sbH, c(t.bar));
    tft.fillRect(TFT_HEIGHT - 4, thumbY, 3, thumbH, c(t.accent));
  }
  drawFooter(menuDepth > 1 ? t.btn1 : "", t.btn2, t.btn3);
}

void menuTick() {
  menuDraw();
}
