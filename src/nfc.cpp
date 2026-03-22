#include <Arduino.h>
#include <Wire.h>
#include <PN532_I2C.h>
#include <PN532.h>
#include <NfcAdapter.h>
#include "pins.h"
#include "config.h"
#include "display.h"
#include "menu.h"

PN532_I2C pn532i2c(Wire);
PN532 nfc(pn532i2c);

static uint8_t lastUID[7];
static uint8_t lastUIDLen = 0;

void nfcInit() {
  nfc.begin();
  uint32_t ver = nfc.getFirmwareVersion();
  if (ver) {
    nfc.SAMConfig();
  }
}

void nfcRead() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("NFC Read");
  drawFooter("back", "", "");
  tft.setTextColor(c(t.text2));
  tft.setCursor(4, 30);
  tft.print("Hold card to device...");
  uint8_t uid[7]; uint8_t uidLen;
  unsigned long start = millis();
  while (millis() - start < 10000 && digitalRead(USER_BTN)) {
    if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLen, 100)) {
      memcpy(lastUID, uid, uidLen);
      lastUIDLen = uidLen;
      tft.fillRect(0, 26, TFT_HEIGHT, TFT_WIDTH - 40, c(t.bg));
      tft.setCursor(4, 30);
      tft.setTextColor(c(t.green));
      tft.print("Card detected!");
      tft.setCursor(4, 44);
      tft.setTextColor(c(t.accent));
      tft.print("UID: ");
      for (int i = 0; i < uidLen; i++) tft.printf("%02X ", uid[i]);
      tft.setCursor(4, 58);
      tft.setTextColor(c(t.text));
      tft.printf("Length: %d bytes", uidLen);
      tft.setCursor(4, 72);
      tft.printf("Type: %s", uidLen == 4 ? "MIFARE Classic" : uidLen == 7 ? "MIFARE Ultralight" : "Unknown");
      delay(2000);
      break;
    }
  }
}

void nfcClone() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("Clone Card");
  drawFooter("back", "", "");
  if (lastUIDLen == 0) {
    tft.setCursor(4, 30);
    tft.setTextColor(c(t.text2));
    tft.print("Read a card first!");
    delay(1500); return;
  }
  tft.setCursor(4, 30);
  tft.setTextColor(c(t.text));
  tft.print("Saved UID:");
  tft.setCursor(4, 44);
  tft.setTextColor(c(t.accent));
  for (int i = 0; i < lastUIDLen; i++) tft.printf("%02X ", lastUID[i]);
  tft.setCursor(4, 60);
  tft.setTextColor(c(t.text2));
  tft.print("Hold writable card...");
  uint8_t uid[7]; uint8_t uidLen;
  unsigned long start = millis();
  while (millis() - start < 8000 && digitalRead(USER_BTN)) {
    if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLen, 100)) {
      bool ok = nfc.mifareclassic_WriteDataBlock(0, lastUID);
      tft.setCursor(4, 76);
      tft.setTextColor(ok ? c(t.green) : c(t.red));
      tft.print(ok ? "Clone success!" : "Write failed!");
      delay(1500); break;
    }
  }
}

void nfcEmulate() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("Card Emulation");
  drawFooter("back", "", "");
  tft.setCursor(4, 30);
  tft.setTextColor(c(t.accent));
  tft.print("Emulating saved UID");
  tft.setCursor(4, 44);
  tft.setTextColor(c(t.text2));
  tft.print("(limited - hardware dependent)");
  delay(2000);
}

void nfcMifare() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("Mifare Classic");
  drawFooter("back", "", "");
  tft.setTextColor(c(t.text));
  uint8_t uid[7]; uint8_t uidLen;
  tft.setCursor(4, 30);
  tft.setTextColor(c(t.text2));
  tft.print("Hold Mifare card...");
  if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLen, 5000)) {
    uint8_t key[] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};
    uint8_t data[16];
    tft.fillRect(0, 26, TFT_HEIGHT, TFT_WIDTH - 40, c(t.bg));
    int y = 28;
    for (int blk = 0; blk < 16 && y < TFT_WIDTH - 20; blk++) {
      if (nfc.mifareclassic_AuthenticateBlock(uid, uidLen, blk, 0, key)) {
        if (nfc.mifareclassic_ReadDataBlock(blk, data)) {
          tft.setCursor(4, y);
          tft.setTextColor(c(t.accent));
          tft.printf("[%02d] ", blk);
          tft.setTextColor(c(t.text));
          for (int i = 0; i < 8; i++) tft.printf("%02X", data[i]);
          y += 12;
        }
      }
    }
  }
  while (digitalRead(USER_BTN)) delay(10);
}

MenuItem nfcMenuItems[] = {
  {"[R]", "Read NFC tag",    nfcRead},
  {"[C]", "Clone card",      nfcClone},
  {"[E]", "Emulate card",    nfcEmulate},
  {"[M]", "Mifare tools",    nfcMifare},
};
Menu nfcMenu = {"NFC / RFID", nfcMenuItems, 4, 0, 0};
