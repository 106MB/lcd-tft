#ifndef ST7789_H
#define ST7789_H

#include "stm32f429xx.h"

#define ST7789_HEIGHT 240
#define ST7789_WIDTH 240

// ST7789 Commands
#define ST7789_SWRESET 	0x01 // Software Reset
#define ST7789_SLPOUT 	0x11 // Sleep out
#define ST7789_NORON	0x13 // Partial Mode off
#define ST7789_INVON	0x21 // Color Inversion On
#define ST7789_DISPON	0x29 // Display On
#define ST7789_CASET	0x2A // Column Address Set
#define ST7789_RASET	0x2B // Row Address Set
#define st7789_RAMWR	0x2C // Write to RAM
#define ST7789_COLMOD	0x3A // Color Mode

// RGB565 16-bit colors
#define black 	0x0000
#define white 	0xFFFF
#define red 	0xF800
#define green 	0x07E0
#define blue 	0x001F
#define yellow 	0xFFE0
#define cyan 	0x07FF
#define magenta 0xF81F
#define gray 	0xF81F
#define orange 	0xFD20



/*
   @brief
   Send data requiring multiple frames

   @param data
   Array of data

   @param size
   Size of array
*/
void st7789_send_data(uint8_t *data, size_t size);


/*
   @brief
   Send single data frame using SPI

   @param frame
   8-bit data frame
*/
void st7789_send_frame(uint8_t frame);

/*
   @brief
   Send a command to the ST7789 IC using SPI

   @param command
   8-bit command defined in ST7789 datasheet
*/
void st7789_send_command(uint8_t command);

/* 
   @brief
   Initialize the ST7789 IC
*/
void init_st7789(void);
#endif // ST7789_H
