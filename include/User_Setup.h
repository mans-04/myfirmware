// TFT_eSPI User Setup for LilyGO T-Embed CC1101
// ST7789V 170x320 display
#pragma once

#define ST7789_DRIVER
#define TFT_WIDTH  170
#define TFT_HEIGHT 320

#define TFT_CS   41
#define TFT_DC   16
#define TFT_MOSI  9
#define TFT_SCLK 11
#define TFT_BL   21

// No RST pin (tied to EN)
#define TFT_RST  -1

#define SPI_FREQUENCY       40000000
#define SPI_READ_FREQUENCY  20000000

#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4

#define SMOOTH_FONT
