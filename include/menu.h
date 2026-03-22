#pragma once
#include <Arduino.h>

struct MenuItem {
  const char* icon;
  const char* label;
  void (*action)();
};

struct Menu {
  const char*  title;
  MenuItem*    items;
  int          count;
  int          selected;
  int          scroll;
};

void menuInit();
void menuTick();
void menuScroll(int delta);
void menuSelect();
void menuBack();
void menuPush(Menu* m);
void menuPop();
void menuDraw();
