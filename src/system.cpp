#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <SPIFFS.h>
#include "config.h"
#include "display.h"
#include "menu.h"
#include "pins.h"

Config gConfig;

void configSave() {
  if (!SPIFFS.begin(true)) return;
  File f = SPIFFS.open("/config.json", "w");
  if (!f) return;
  DynamicJsonDocument doc(2048);
  doc["wifiSSID"]   = gConfig.wifiSSID;
  doc["wifiPass"]   = gConfig.wifiPass;
  doc["dcToken"]    = gConfig.dcToken;
  doc["dcChannel"]  = gConfig.dcChannel;
  doc["rfFreq"]     = gConfig.rfFreq;
  doc["sound"]      = gConfig.soundEnabled;
  doc["vol"]        = gConfig.volume;
  JsonObject th     = doc.createNestedObject("theme");
  th["bg"]          = gConfig.theme.bg;
  th["bar"]         = gConfig.theme.bar;
  th["sel"]         = gConfig.theme.sel;
  th["footer"]      = gConfig.theme.footer;
  th["text"]        = gConfig.theme.text;
  th["accent"]      = gConfig.theme.accent;
  th["text2"]       = gConfig.theme.text2;
  th["fontSz"]      = gConfig.theme.fontSz;
  th["itemH"]       = gConfig.theme.itemH;
  th["ledMode"]     = gConfig.theme.ledMode;
  th["ledBright"]   = gConfig.theme.ledBright;
  th["ledColor"]    = gConfig.theme.ledColor;
  th["fwName"]      = gConfig.theme.fwName;
  th["btn1"]        = gConfig.theme.btn1;
  th["btn2"]        = gConfig.theme.btn2;
  th["btn3"]        = gConfig.theme.btn3;
  serializeJson(doc, f);
  f.close();
}

void configLoad() {
  if (!SPIFFS.begin(true)) return;
  if (!SPIFFS.exists("/config.json")) { configSave(); return; }
  File f = SPIFFS.open("/config.json", "r");
  if (!f) return;
  DynamicJsonDocument doc(2048);
  if (deserializeJson(doc, f) != DeserializationError::Ok) { f.close(); return; }
  f.close();
  strlcpy(gConfig.wifiSSID,   doc["wifiSSID"]  | "", 64);
  strlcpy(gConfig.wifiPass,   doc["wifiPass"]  | "", 64);
  strlcpy(gConfig.dcToken,    doc["dcToken"]   | "", 128);
  strlcpy(gConfig.dcChannel,  doc["dcChannel"] | "", 32);
  gConfig.rfFreq        = doc["rfFreq"]   | 433.920f;
  gConfig.soundEnabled  = doc["sound"]    | true;
  gConfig.volume        = doc["vol"]      | 60;
  if (doc.containsKey("theme")) {
    JsonObject th = doc["theme"];
    gConfig.theme.bg       = th["bg"]      | 0x000000;
    gConfig.theme.bar      = th["bar"]     | 0x1a1a2e;
    gConfig.theme.sel      = th["sel"]     | 0x1e3a5f;
    gConfig.theme.footer   = th["footer"]  | 0x111111;
    gConfig.theme.text     = th["text"]    | 0xd0d0d0;
    gConfig.theme.accent   = th["accent"]  | 0x4488ff;
    gConfig.theme.text2    = th["text2"]   | 0x888888;
    gConfig.theme.fontSz   = th["fontSz"]  | 10;
    gConfig.theme.itemH    = th["itemH"]   | 18;
    gConfig.theme.ledMode  = th["ledMode"] | 0;
    gConfig.theme.ledBright= th["ledBright"]| 80;
    gConfig.theme.ledColor = th["ledColor"]| 0x0000ff;
    strlcpy(gConfig.theme.fwName, th["fwName"] | "MyFirmware", 32);
    strlcpy(gConfig.theme.btn1,   th["btn1"]   | "back", 12);
    strlcpy(gConfig.theme.btn2,   th["btn2"]   | "sel",  12);
    strlcpy(gConfig.theme.btn3,   th["btn3"]   | "ok",   12);
  }
}

void sysInfo() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("Device Info");
  drawFooter("back", "", "");
  int y = 28;
  tft.setTextSize(1);
  auto row = [&](const char* k, String v) {
    tft.setCursor(4, y); tft.setTextColor(c(t.text2)); tft.print(k);
    tft.setCursor(TFT_HEIGHT/2, y); tft.setTextColor(c(t.accent)); tft.print(v);
    y += 14;
  };
  row("Firmware:", gConfig.theme.fwName);
  row("Version:", "1.0.0");
  row("CPU:", String(getCpuFrequencyMhz()) + " MHz");
  row("Free heap:", String(ESP.getFreeHeap()/1024) + " KB");
  row("Flash:", String(ESP.getFlashChipSize()/1024/1024) + " MB");
  row("SPIFFS:", SPIFFS.usedBytes() ? (String(SPIFFS.usedBytes()/1024) + " KB used") : "empty");
  row("WiFi:", WiFi.status()==WL_CONNECTED ? WiFi.localIP().toString() : "off");
  row("Battery:", "~87%");
  while (digitalRead(USER_BTN)) delay(10);
}

void sysSettings() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("Settings");
  drawFooter("back", "", "save");
  tft.setCursor(4, 30);
  tft.setTextColor(c(t.text2));
  tft.print("Settings saved to");
  tft.setCursor(4, 44);
  tft.print("/config.json on flash.");
  tft.setCursor(4, 60);
  tft.setTextColor(c(t.accent));
  tft.print("Edit via web UI:");
  tft.setCursor(4, 74);
  tft.setTextColor(c(t.text));
  if (WiFi.status() == WL_CONNECTED) {
    tft.printf("http://%s", WiFi.localIP().toString().c_str());
  } else {
    tft.print("Connect WiFi first");
  }
  configSave();
  delay(2000);
}

void sysDeepSleep() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  tft.setCursor(TFT_HEIGHT/2 - 30, TFT_WIDTH/2);
  tft.setTextColor(c(t.text2));
  tft.print("Sleeping...");
  delay(500);
  tft.fillScreen(TFT_BLACK);
  ledcWrite(0, 0);
  esp_sleep_enable_ext0_wakeup((gpio_num_t)ENC_BTN, 0);
  esp_deep_sleep_start();
}

void sysReboot() {
  tft.fillScreen(TFT_BLACK);
  delay(200);
  ESP.restart();
}

MenuItem sysMenuItems[] = {
  {"[I]", "Device info",    sysInfo},
  {"[S]", "Settings",       sysSettings},
  {"[Z]", "Deep sleep",     sysDeepSleep},
  {"[R]", "Reboot",         sysReboot},
};
Menu sysMenu = {"System", sysMenuItems, 4, 0, 0};
