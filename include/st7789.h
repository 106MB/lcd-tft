#ifndef ST7789_H
#define ST7789_H

#include "stm32f429xx.h"
#include "stddef.h"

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
#define ST7789_RAMWR	0x2C // Write to RAM
#define ST7789_COLMOD	0x3A // Color Mode

// RGB565 16-bit colors
#define black 	0x0000
#define white 	0xFFFF
#define red 	0xF800
#define green 	0x07E0
#define blue 	0x001F
#define yellow  0xFFE0
#define cyan 	0x07FF
#define magenta 0xF81F
#define gray 	0x8410
#define orange 	0xFD20

/*
   @brief
   Generate Plasma using math functions
*/
void st7789_draw_plasma(void);

/*
   @brief
   Draw a line from one coordinate to another
   Using Bresenham's Line algorithm

   @param x0
   Starting x-coordinate
   @param y0
   Starting y-coordinate
   @param x1
   Ending x-coordinate
   @param y1
   Ending y-coordinate
*/
void st7789_draw_line(int x0, int y0, int x1, int y1, uint16_t color);

/* 
   @brief
   Draw single pixel at specified location 

   @param x
   X-coordinate

   @param y
   Y-coordinate

   @param color
   Color of pixel
*/


void st7789_draw_pixel(uint16_t x, uint16_t y, uint16_t color);
/*
   @brief
   Fill screen with one color

   @param color
   16-bit RGB565 color
*/
void st7789_fill_color(uint16_t color);

/*
   @brief
   Set the Address window of target LCD using the RASET and CASET commands
   Write the values to memory using RAMWR command

   @param x0
   	Column Start Value
   @param y0
   	Row Start Value
   @param x1
   	Column End Value
   @param y1
   	Row End Value

*/
void st7789_set_address_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);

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
void st7789_init(void);
#endif // ST7789_H
