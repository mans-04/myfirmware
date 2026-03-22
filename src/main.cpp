#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include "pins.h"
#include "config.h"
#include "display.h"
#include "menu.h"

// Module inits (defined in each .cpp)
void ledsInit();
void ledsTick();
void irInit();
void nfcInit();
void rfInit();

// Encoder state
volatile int  encPos     = 0;
volatile bool encChanged = false;
static   int  lastEncPos = 0;

void IRAM_ATTR encoderISR() {
  static uint8_t lastAB = 0;
  uint8_t a = digitalRead(ENC_A);
  uint8_t b = digitalRead(ENC_B);
  uint8_t ab = (a << 1) | b;
  if (ab != lastAB) {
    if ((lastAB == 0b10 && ab == 0b00) || (lastAB == 0b01 && ab == 0b11)) encPos++;
    if ((lastAB == 0b00 && ab == 0b10) || (lastAB == 0b11 && ab == 0b01)) encPos--;
    lastAB = ab;
    encChanged = true;
  }
}

void setup() {
  Serial.begin(115200);

  // Power on
  pinMode(BOARD_PWR_EN, OUTPUT);
  digitalWrite(BOARD_PWR_EN, HIGH);
  delay(100);

  // Buttons
  pinMode(ENC_A,    INPUT_PULLUP);
  pinMode(ENC_B,    INPUT_PULLUP);
  pinMode(ENC_BTN,  INPUT_PULLUP);
  pinMode(USER_BTN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENC_A), encoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_B), encoderISR, CHANGE);

  // I2C
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(400000);

  // Load config from flash
  configLoad();

  // Display
  dispInit();

  // Boot animation
  bootAnim();

  // LEDs
  ledsInit();

  // NFC
  nfcInit();

  // RF
  rfInit();

  // IR
  irInit();

  // Menu
  menuInit();
}

static unsigned long lastLedTick = 0;
static bool encBtnLast  = HIGH;
static bool userBtnLast = HIGH;

void loop() {
  // Encoder rotation
  if (encChanged) {
    encChanged = false;
    int delta = encPos - lastEncPos;
    lastEncPos = encPos;
    if (delta != 0) menuScroll(delta);
  }

  // Encoder button (select)
  bool encBtnNow = digitalRead(ENC_BTN);
  if (encBtnNow == LOW && encBtnLast == HIGH) {
    delay(30); // debounce
    if (digitalRead(ENC_BTN) == LOW) menuSelect();
  }
  encBtnLast = encBtnNow;

  // User/side button (back)
  bool userBtnNow = digitalRead(USER_BTN);
  if (userBtnNow == LOW && userBtnLast == HIGH) {
    delay(30);
    if (digitalRead(USER_BTN) == LOW) menuBack();
  }
  userBtnLast = userBtnNow;

  // Menu draw
  menuTick();

  // LED tick (~30fps)
  if (millis() - lastLedTick > 33) {
    lastLedTick = millis();
    ledsTick();
  }

  delay(5);
}
