#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <IRrecv.h>
#include <IRutils.h>
#include "pins.h"
#include "config.h"
#include "display.h"
#include "menu.h"

IRsend  irSend(IR_TX_PIN);
IRrecv  irRecv(IR_RX_PIN);
decode_results irResults;

static uint16_t recIRBuf[1024];
static uint16_t recIRLen = 0;
static uint32_t recIRFreq = 38000;

void irInit() {
  irSend.begin();
  irRecv.enableIRIn();
  pinMode(IR_TX_PIN, OUTPUT);
}

void irReceive() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("IR Receiver");
  drawFooter("back", "", "");
  tft.setTextColor(c(t.text2));
  tft.setCursor(4, 30);
  tft.print("Point remote at device...");
  irRecv.enableIRIn();
  unsigned long start = millis();
  while (digitalRead(USER_BTN) && millis() - start < 15000) {
    if (irRecv.decode(&irResults)) {
      tft.fillRect(0, 26, TFT_HEIGHT, TFT_WIDTH - 40, c(t.bg));
      tft.setCursor(4, 30);
      tft.setTextColor(c(t.green));
      tft.print("Signal received!");
      tft.setCursor(4, 44);
      tft.setTextColor(c(t.accent));
      tft.printf("Protocol: %s", typeToString(irResults.decode_type).c_str());
      tft.setCursor(4, 58);
      tft.setTextColor(c(t.text));
      tft.printf("Value: 0x%08X", (unsigned)irResults.value);
      tft.setCursor(4, 72);
      tft.printf("Bits: %d", irResults.bits);
      recIRLen = irResults.rawlen;
      if (recIRLen > 1023) recIRLen = 1023;
      for (uint16_t i = 0; i < recIRLen; i++) recIRBuf[i] = irResults.rawbuf[i] * RAWTICK;
      recIRFreq = 38000;
      irRecv.resume();
      start = millis();
    }
    delay(50);
  }
}

void irSendSaved() {
  if (recIRLen == 0) {
    tft.fillScreen(c(gConfig.theme.bg));
    drawTopBar("IR Send");
    tft.setCursor(4, 30);
    tft.setTextColor(c(gConfig.theme.text2));
    tft.print("No signal recorded!");
    delay(1200); return;
  }
  irSend.sendRaw(recIRBuf, recIRLen, recIRFreq / 1000);
  tft.fillScreen(c(gConfig.theme.bg));
  drawTopBar("IR Sent");
  tft.setCursor(4, 30);
  tft.setTextColor(c(gConfig.theme.green));
  tft.print("Signal sent!");
  delay(800);
}

// TV-B-Gone — power codes for common brands
void irTVBGone() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("TV-B-Gone");
  drawFooter("stop", "", "");
  tft.setCursor(4, 30);
  tft.setTextColor(c(t.amber));
  tft.print("Sending TV power codes...");
  // Samsung
  irSend.sendSAMSUNG(0xE0E040BF, 32);  delay(200);
  // Sony
  irSend.sendSony(0xA90, 12);           delay(200);
  // LG
  irSend.sendLG(0x20DF10EF, 32);        delay(200);
  // Philips
  irSend.sendRC5(0x0C, 12);             delay(200);
  // Panasonic
  irSend.sendPanasonic(0x4004, 0x100BCBD); delay(200);
  // Sharp
  irSend.sendSharpRaw(0x2AD, 15);       delay(200);
  // Toshiba (NEC)
  irSend.sendNEC(0x02FD48B7, 32);       delay(200);
  tft.setCursor(4, 44);
  tft.setTextColor(c(t.green));
  tft.print("All codes sent!");
  delay(1500);
}

void irBruteForce() {
  Theme& t = gConfig.theme;
  tft.fillScreen(c(t.bg));
  drawTopBar("IR Brute Force");
  drawFooter("stop", "", "");
  tft.setCursor(4, 30);
  tft.setTextColor(c(t.text));
  tft.print("Sending NEC codes...");
  for (uint32_t code = 0; code < 0xFFFF && digitalRead(USER_BTN); code++) {
    irSend.sendNEC(code, 32);
    delay(80);
    if (code % 100 == 0) {
      tft.fillRect(4, 44, TFT_HEIGHT - 8, 10, c(t.bg));
      tft.setCursor(4, 44);
      tft.setTextColor(c(t.accent));
      tft.printf("Code: 0x%04X", (unsigned)code);
    }
  }
}

MenuItem irMenuItems[] = {
  {"[R]", "IR receiver",   irReceive},
  {"[S]", "Send saved",    irSendSaved},
  {"[T]", "TV-B-Gone",     irTVBGone},
  {"[B]", "Brute force",   irBruteForce},
};
Menu irMenu = {"Infrared", irMenuItems, 4, 0, 0};
