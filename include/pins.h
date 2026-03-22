#pragma once

// Power
#define BOARD_PWR_EN        15

// WS2812B RGB LEDs (8 on rotary wheel)
#define WS2812_PIN          14
#define WS2812_NUM          8

// IR
#define IR_TX_PIN           2
#define IR_RX_PIN           1

// Microphone PDM
#define MIC_DATA            42
#define MIC_CLK             39

// Speaker
#define SPK_BCLK            46
#define SPK_LRC             40
#define SPK_DIN             7

// Display ST7789V 320x170
#define TFT_CS              41
#define TFT_MOSI            9
#define TFT_SCLK            11
#define TFT_DC              16
#define TFT_BL              21
#define TFT_WIDTH           170
#define TFT_HEIGHT          320

// Rotary encoder
#define ENC_A               4
#define ENC_B               5
#define ENC_BTN             0
#define USER_BTN            6

// I2C (PN532 + BQ27220 + BQ25896)
#define I2C_SDA             8
#define I2C_SCL             18
#define PN532_I2C_ADDR      0x24

// CC1101 SPI
#define CC1101_CS           34
#define CC1101_GDO0         33
