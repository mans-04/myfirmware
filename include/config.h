#pragma once
#include <Arduino.h>

struct Theme {
  uint32_t bg       = 0x000000;
  uint32_t bar      = 0x1a1a2e;
  uint32_t sel      = 0x1e3a5f;
  uint32_t footer   = 0x111111;
  uint32_t text     = 0xd0d0d0;
  uint32_t accent   = 0x4488ff;
  uint32_t text2    = 0x888888;
  uint8_t  fontSz   = 10;
  uint8_t  itemH    = 18;
  uint8_t  ledMode  = 0;   // 0=breathe 1=rainbow 2=solid 3=off
  uint8_t  ledBright= 80;
  uint32_t ledColor = 0x0000ff;
  char     fwName[32] = "MyFirmware";
  char     btn1[12]   = "back";
  char     btn2[12]   = "sel";
  char     btn3[12]   = "ok";
};

struct Config {
  char     wifiSSID[64]  = "";
  char     wifiPass[64]  = "";
  char     dcToken[128]  = "";
  char     dcChannel[32] = "";
  float    rfFreq        = 433.920f;
  uint8_t  rfModulation  = 0;
  bool     soundEnabled  = true;
  uint8_t  volume        = 60;
  bool     pinLock       = false;
  char     pin[8]        = "";
  bool     stealthMode   = false;
  Theme    theme;
};

extern Config gConfig;
