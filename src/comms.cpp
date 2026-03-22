#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"
#include "display.h"
#include "menu.h"
#include "pins.h"

struct ChatMessage { char sender[24]; char text[120]; };
static ChatMessage chatHistory[20];
static int chatCount = 0;

void discordSend(const char* msg) {
  if (WiFi.status() != WL_CONNECTED) return;
  if (strlen(gConfig.dcToken) == 0) return;
  HTTPClient http;
  String url = "https://discord.com/api/v10/channels/";
  url += gConfig.dcChannel;
  url += "/messages";
  http.begin(url);
  http.addHeader("Authorization", "Bot " + String(gConfig.dcToken));
  http.addHeader("Content-Type", "application/json");
  String body = "{\"content\":\"";
  body += msg;
  body += "\"}";
  http.POST(body);
  http.end();
}

void discordRead() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("Discord");
  drawFooter("back", "", "send");
  if (WiFi.status() != WL_CONNECTED) {
    tft.setCursor(4, 30);
    tft.setTextColor(c(t.red));
    tft.print("Not connected to WiFi!");
    tft.setCursor(4, 44);
    tft.setTextColor(c(t.text2));
    tft.print("Connect in WiFi menu first.");
    delay(2000); return;
  }
  if (strlen(gConfig.dcToken) == 0) {
    tft.setCursor(4, 30);
    tft.setTextColor(c(t.red));
    tft.print("No Discord token set!");
    tft.setCursor(4, 44);
    tft.setTextColor(c(t.text2));
    tft.print("Set in Settings > Config.");
    delay(2000); return;
  }
  HTTPClient http;
  String url = "https://discord.com/api/v10/channels/";
  url += gConfig.dcChannel;
  url += "/messages?limit=8";
  http.begin(url);
  http.addHeader("Authorization", "Bot " + String(gConfig.dcToken));
  int code = http.GET();
  if (code == 200) {
    String resp = http.getString();
    DynamicJsonDocument doc(4096);
    deserializeJson(doc, resp);
    chatCount = 0;
    int y = 26;
    tft.fillRect(0, 24, TFT_HEIGHT, TFT_WIDTH - 40, c(t.bg));
    for (int i = min((int)doc.size()-1, 7); i >= 0 && y < TFT_WIDTH - 20; i--) {
      String author = doc[i]["author"]["username"].as<String>();
      String content = doc[i]["content"].as<String>();
      tft.setCursor(4, y);
      tft.setTextColor(c(t.accent));
      tft.print(author.substring(0,10));
      tft.print(": ");
      tft.setTextColor(c(t.text));
      tft.print(content.substring(0,22));
      y += 13;
    }
  } else {
    tft.setCursor(4, 30);
    tft.setTextColor(c(t.red));
    tft.printf("HTTP error: %d", code);
  }
  http.end();
  while (digitalRead(USER_BTN)) delay(10);
}

void radioCall() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("Radio Call (PTT)");
  drawFooter("end", "push2talk", "");
  tft.setCursor(4, 30);
  tft.setTextColor(c(t.accent));
  tft.printf("Freq: %.3f MHz", gConfig.rfFreq);
  tft.setCursor(4, 44);
  tft.setTextColor(c(t.text2));
  tft.print("Hold middle button to talk");
  tft.setCursor(4, 58);
  tft.print("Release to listen");
  bool talking = false;
  while (digitalRead(USER_BTN)) {
    bool btnDown = !digitalRead(ENC_BTN);
    if (btnDown && !talking) {
      talking = true;
      tft.fillRect(4, 72, TFT_HEIGHT - 8, 12, c(t.bg));
      tft.setCursor(4, 72);
      tft.setTextColor(c(t.red));
      tft.print("[TRANSMITTING]");
    } else if (!btnDown && talking) {
      talking = false;
      tft.fillRect(4, 72, TFT_HEIGHT - 8, 12, c(t.bg));
      tft.setCursor(4, 72);
      tft.setTextColor(c(t.green));
      tft.print("[LISTENING]");
    }
    delay(20);
  }
}

void onDeviceChat() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("Local Chat");
  drawFooter("back", "", "");
  tft.setCursor(4, 30);
  tft.setTextColor(c(t.text2));
  tft.print("Chat over LoRa or");
  tft.setCursor(4, 44);
  tft.print("WiFi local network.");
  tft.setCursor(4, 60);
  tft.setTextColor(c(t.accent));
  tft.print("Broadcast mode ready.");
  delay(2000);
}

MenuItem commsMenuItems[] = {
  {"[D]", "Discord",      discordRead},
  {"[C]", "Radio call",   radioCall},
  {"[T]", "Local chat",   onDeviceChat},
};
Menu commsMenu = {"Comms & Calls", commsMenuItems, 3, 0, 0};
