#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include "config.h"
#include "display.h"
#include "menu.h"
#include "pins.h"

void wifiScan() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("WiFi Scanner");
  drawFooter("back", "", "rescan");
  tft.setTextColor(c(t.text2));
  tft.setCursor(4, 28);
  tft.print("Scanning...");
  int n = WiFi.scanNetworks(false, true);
  tft.fillRect(0, 24, TFT_HEIGHT, TFT_WIDTH - 40, c(t.bg));
  int y = 26;
  for (int i = 0; i < n && y < TFT_WIDTH - 16; i++) {
    tft.fillRect(0, y, TFT_HEIGHT, 13, i % 2 == 0 ? c(t.bg) : c(t.bar));
    tft.setCursor(4, y + 2);
    tft.setTextColor(c(t.text));
    tft.print(WiFi.SSID(i).substring(0,20));
    int rssi = WiFi.RSSI(i);
    tft.setCursor(TFT_HEIGHT - 36, y + 2);
    tft.setTextColor(c(rssi > -60 ? t.green : rssi > -80 ? t.amber : t.red));
    tft.printf("%d", rssi);
    y += 13;
  }
  while (digitalRead(USER_BTN)) delay(10);
  WiFi.scanDelete();
}

void wifiDeauth() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("Deauth Attack");
  tft.setCursor(4, 30);
  tft.setTextColor(c(t.text2));
  tft.print("Scan networks first,");
  tft.setCursor(4, 44);
  tft.print("then select target.");
  tft.setCursor(4, 60);
  tft.setTextColor(c(t.amber));
  tft.print("For educational use only.");
  delay(2000);
}

void wifiEvilPortal() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("Evil Portal");
  tft.setCursor(4, 30);
  tft.setTextColor(c(t.text));
  tft.print("Starting AP...");
  WiFi.softAP("Free_WiFi", NULL);
  IPAddress ip = WiFi.softAPIP();
  tft.setCursor(4, 44);
  tft.setTextColor(c(t.accent));
  tft.printf("SSID: Free_WiFi");
  tft.setCursor(4, 58);
  tft.printf("IP: %s", ip.toString().c_str());
  tft.setCursor(4, 72);
  tft.setTextColor(c(t.green));
  tft.print("Portal running!");
  tft.setCursor(4, 86);
  tft.setTextColor(c(t.text2));
  tft.print("Press back to stop.");
  while (digitalRead(USER_BTN)) delay(50);
  WiFi.softAPdisconnect(true);
}

void wifiConnect() {
  Theme& t = gConfig.theme;
  if (strlen(gConfig.wifiSSID) == 0) {
    tft.fillScreen(c(t.bg));
    drawTopBar("WiFi Connect");
    tft.setCursor(4, 30);
    tft.setTextColor(c(t.text2));
    tft.print("No SSID configured.");
    tft.setCursor(4, 44);
    tft.print("Set via Settings menu.");
    delay(1500); return;
  }
  WiFi.begin(gConfig.wifiSSID, gConfig.wifiPass);
  tft.fillScreen(c(t.bg));
  drawTopBar("Connecting...");
  tft.setCursor(4, 30);
  tft.setTextColor(c(t.text));
  tft.printf("SSID: %s", gConfig.wifiSSID);
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 20) {
    delay(500); tries++;
    tft.fillRect(4, 44, TFT_HEIGHT - 8, 10, c(t.bg));
    tft.setCursor(4, 44);
    tft.setTextColor(c(t.accent));
    tft.printf("Connecting... %d", tries);
  }
  tft.setCursor(4, 58);
  if (WiFi.status() == WL_CONNECTED) {
    tft.setTextColor(c(t.green));
    tft.print("Connected!");
    tft.setCursor(4, 72);
    tft.setTextColor(c(t.text2));
    tft.printf("IP: %s", WiFi.localIP().toString().c_str());
  } else {
    tft.setTextColor(c(t.red));
    tft.print("Failed to connect.");
  }
  delay(1500);
}

void wifiSSHClient() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("SSH Client");
  tft.setCursor(4, 30);
  tft.setTextColor(c(t.text2));
  tft.print("SSH via serial bridge.");
  tft.setCursor(4, 44);
  tft.print("Connect USB and use");
  tft.setCursor(4, 58);
  tft.print("terminal at 115200.");
  delay(2000);
}

MenuItem wifiMenuItems[] = {
  {"[S]", "Scan networks",  wifiScan},
  {"[C]", "Connect WiFi",   wifiConnect},
  {"[D]", "Deauth attack",  wifiDeauth},
  {"[E]", "Evil portal",    wifiEvilPortal},
  {"[H]", "SSH client",     wifiSSHClient},
};
Menu wifiMenu = {"Wi-Fi", wifiMenuItems, 5, 0, 0};
