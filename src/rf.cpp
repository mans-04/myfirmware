#include <Arduino.h>
#include <ELECHOUSE_CC1101_SRC_DRV.h>
#include "pins.h"
#include "config.h"
#include "display.h"
#include "menu.h"

static bool rfReady = false;
static uint8_t rfBuf[64];
static uint8_t rfLen = 0;

void rfInit() {
  ELECHOUSE_cc1101.setSpiPin(SCK, MISO, MOSI, CC1101_CS);
  ELECHOUSE_cc1101.Init();
  ELECHOUSE_cc1101.setMHZ(gConfig.rfFreq);
  rfReady = ELECHOUSE_cc1101.getCC1101();
}

// Sub-GHz frequency scanner
void rfScan() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("RF Scanner");
  drawFooter("back", "", "scan");
  tft.setTextColor(c(t.text));
  tft.setTextSize(1);
  float freqs[] = {300,315,330,345,390,418,433.92f,438,868,915};
  int y = 28;
  for (int i = 0; i < 10 && y < TFT_WIDTH - 20; i++) {
    ELECHOUSE_cc1101.setMHZ(freqs[i]);
    delay(20);
    int rssi = ELECHOUSE_cc1101.getRssi();
    tft.setCursor(4, y);
    tft.setTextColor(c(t.accent));
    tft.printf("%.2f MHz", freqs[i]);
    tft.setTextColor(c(rssi > -70 ? t.accent : t.text2));
    tft.printf("  %d dBm", rssi);
    y += 14;
  }
  ELECHOUSE_cc1101.setMHZ(gConfig.rfFreq);
  while (digitalRead(USER_BTN)) delay(10);
}

// Record signal
static uint32_t recBuf[512];
static int recLen = 0;

void rfRecord() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("Record Signal");
  drawFooter("back", "", "stop");
  tft.setTextColor(c(t.accent));
  tft.setCursor(4, 30);
  tft.printf("Freq: %.3f MHz", gConfig.rfFreq);
  tft.setTextColor(c(t.text));
  tft.setCursor(4, 46);
  tft.print("Waiting for signal...");
  ELECHOUSE_cc1101.SetRx();
  recLen = 0;
  unsigned long start = millis();
  while (digitalRead(USER_BTN) && millis() - start < 15000) {
    if (ELECHOUSE_cc1101.CheckReceiveFlag()) {
      rfLen = ELECHOUSE_cc1101.ReceiveData(rfBuf);
      if (rfLen && recLen < 512) {
        recBuf[recLen++] = millis() - start;
        ELECHOUSE_cc1101.SetRx();
        tft.fillRect(4, 60, TFT_HEIGHT - 8, 10, c(t.bg));
        tft.setCursor(4, 60);
        tft.setTextColor(c(t.green));
        tft.printf("Captured %d packets", recLen);
      }
    }
  }
  tft.setCursor(4, 78);
  tft.setTextColor(c(t.text));
  if (recLen > 0) {
    tft.printf("Done! %d packets saved", recLen);
  } else {
    tft.print("No signal captured.");
  }
  delay(1500);
}

void rfReplay() {
  if (recLen == 0) {
    tft.fillScreen(c(gConfig.theme.bg));
    drawTopBar("Replay");
    tft.setCursor(4, 30);
    tft.setTextColor(c(gConfig.theme.text2));
    tft.print("No recorded signal!");
    delay(1500);
    return;
  }
  ELECHOUSE_cc1101.SetTx();
  for (int i = 0; i < 3; i++) {
    ELECHOUSE_cc1101.SendData(rfBuf, rfLen);
    delay(100);
  }
  ELECHOUSE_cc1101.SetRx();
}

void rfJammer() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("RF Jammer");
  drawFooter("stop", "", "");
  tft.setTextColor(c(t.red));
  tft.setCursor(4, 30);
  tft.print("JAMMING - PRESS BACK TO STOP");
  float freqs[] = {315,433.92f,868,915};
  while (digitalRead(USER_BTN)) {
    for (int i = 0; i < 4; i++) {
      ELECHOUSE_cc1101.setMHZ(freqs[i]);
      ELECHOUSE_cc1101.SetTx();
      uint8_t noise[8] = {0xFF,0xAA,0x55,0xFF,0x00,0xAA,0xFF,0x55};
      ELECHOUSE_cc1101.SendData(noise, 8);
      delayMicroseconds(500);
    }
  }
  ELECHOUSE_cc1101.setMHZ(gConfig.rfFreq);
  ELECHOUSE_cc1101.SetRx();
}

void rfBruteForce() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("RF Brute Force");
  drawFooter("stop", "", "");
  tft.setTextColor(c(t.text));
  tft.setCursor(4, 30);
  tft.printf("Freq: %.3f MHz", gConfig.rfFreq);
  ELECHOUSE_cc1101.SetTx();
  for (uint32_t code = 0; code < 0xFFFFFF && digitalRead(USER_BTN); code++) {
    uint8_t buf[3] = {(uint8_t)(code>>16),(uint8_t)(code>>8),(uint8_t)(code)};
    ELECHOUSE_cc1101.SendData(buf, 3);
    delay(2);
    if (code % 1000 == 0) {
      tft.fillRect(4, 44, TFT_HEIGHT - 8, 12, c(t.bg));
      tft.setCursor(4, 44);
      tft.setTextColor(c(t.accent));
      tft.printf("Code: %06X", (unsigned)code);
    }
  }
  ELECHOUSE_cc1101.SetRx();
}

MenuItem rfMenuItems[] = {
  {"[S]", "Frequency scanner", rfScan},
  {"[R]", "Record signal",     rfRecord},
  {"[P]", "Replay signal",     rfReplay},
  {"[J]", "RF Jammer",         rfJammer},
  {"[B]", "Brute force",       rfBruteForce},
};
Menu rfMenu = {"Sub-GHz RF", rfMenuItems, 5, 0, 0};
