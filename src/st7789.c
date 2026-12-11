#include "spi.h"
#include "gpio.h"
#include "st7789.h"
#include <math.h>
#include <complex.h>

#define SIZE_OF (((size_of(x)) / size_of(x[0])))
#define DC_HIGH	GPIOD->BSRR = GPIO_BSRR_BS14
#define DC_LOW 	GPIOD->BSRR = GPIO_BSRR_BR14
#define RST_HIGH GPIOD->BSRR = GPIO_BSRR_BS15
#define RST_LOW	GPIOD->BSRR = GPIO_BSRR_BR15

#define X_SHIFT 0
#define Y_SHIFT 0

#define COLOR orange

static inline void spin(volatile uint32_t count) {
	while (count--) asm("nop");
}

// Get rid of write function and toggle bit directly?
void st7789_send_data(uint8_t *data, size_t size){
	// Pull DC High for data
	DC_HIGH;

	spi_transmit_data(data, size);
}

void st7789_send_frame(uint8_t frame){
	// Pull DC High for data
	DC_HIGH;

	spi_transmit_data(&frame, 1);

}

void st7789_send_command(uint8_t command){
	// Pull DC LOW for command
	DC_LOW;

	spi_transmit_data(&command, 1);
}
// TODO
// Write send data commands and st7789 init function
// write function to write one pixel
// write function to fill screen with color using send pixel

void st7789_init(void){
	// PD14 = GPIOD D/C, PD15 = GPIOD Reset

	// Clock GPIOD	
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;

	// Set PD14, PD15 to output mode
	gpio_set_mode(GPIOD, GPIO_MODER_MODER14,GPIO_MODER_MODER14_0);
	gpio_set_mode(GPIOD, GPIO_MODER_MODER15,GPIO_MODER_MODER15_0);

	// HARDWARE AND SOFTWARE RESET SEQUENCE
	// Hold RST low for minimum 10us to reset hardware
	// Set RST back to high
	// Send software reset command
	// Wait 5us before sending new command following software reset
	// Must wait 120ms before sending sleep out command
	spin(50);
	RST_LOW;
	spin(200);
	RST_HIGH;
	spin(200);
	st7789_send_command(ST7789_SWRESET);
	spin(200);
	st7789_send_command(ST7789_SLPOUT);
	spin(200);

	// Set 16-bit color mode. 0x55 = 16-bit color
	st7789_send_command(ST7789_COLMOD);
	st7789_send_frame(0x55);
	
	// Wait 120ms before exiting sleep mode (around 1.92e6 cycles)
	spin(1920000);
	st7789_send_command(ST7789_INVON);
	st7789_send_command(ST7789_NORON);
	st7789_send_command(ST7789_DISPON);
	spin(100);

	// Fill Screen with Color
	st7789_fill_color(white);
	st7789_draw_plasma();

	// TODO 
	// Write set_address_window
	// WRITE draw_pixel
	// Write fill_color using draw pixel
}

///////////////////////////////////////////////////////////
// GRAPHICS AND HELPER FUNCTIONS
///////////////////////////////////////////////////////////
void st7789_set_address_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1){
	uint16_t x_start = x0 + X_SHIFT;
	uint16_t x_end = x1 + X_SHIFT;
	uint16_t y_start = y0 + Y_SHIFT;
	uint16_t y_end = y1 + Y_SHIFT;

	// Set Column Address
	st7789_send_command(ST7789_CASET);
	uint8_t width[] = {(uint8_t)(x_start >> 8), (uint8_t)(x_start & 0xff), (uint8_t)(x_end >> 8), (uint8_t)(x_end & 0xff)};
	st7789_send_data(width, sizeof(width));

	// Set Row Address
	st7789_send_command(ST7789_RASET);
	uint8_t height[] = {(uint8_t)(y_start >> 8), (uint8_t)(y_start & 0xff), (uint8_t)(y_end >> 8), (uint8_t)(y_end & 0xff)};
	st7789_send_data(height, sizeof(height));
	
	// Write Adress Data to Memory
	st7789_send_command(ST7789_RAMWR);
}

void st7789_fill_color(uint16_t color){
	// Set Address window
	st7789_set_address_window(0, 0, ST7789_WIDTH - 1, ST7789_HEIGHT - 1);

	uint8_t fill_color[] = {(uint8_t)(color >> 8), (uint8_t)(color & 0xff)};

	for (uint32_t i = 0; i < ST7789_HEIGHT; i++){
		for (uint32_t j = 0; j < ST7789_WIDTH; j++){
			st7789_send_data(fill_color, sizeof(fill_color));
		}
	}
}
	
void st7789_draw_pixel(uint16_t x, uint16_t y, uint16_t color){
	if(x >= ST7789_WIDTH || y >= ST7789_HEIGHT) return;

	// Set Address window
	st7789_set_address_window(x, y, x, y);

	uint8_t pixel[] = {(uint8_t)(color >> 8), (uint8_t)(color & 0xff)};

	st7789_send_data(pixel, sizeof(pixel));
}

void st7789_draw_line(int x0, int y0, int x1, int y1, uint16_t color){
	if(x0 >= ST7789_WIDTH || y0 >= ST7789_HEIGHT || x1 >= ST7789_WIDTH || y1 >= ST7789_HEIGHT || 
			x0 < 0 || x1 < 0 || y0 < 0 || y1 < 0) return;
	int dx = x1 - x0;
	int dy = y1 - y0;
	int yi = 1;
	int D = (2 * dy) - dx;
	int y = y0;
	
	if (dy < 0){
		yi = -1;
		dy = -dy;
	}

	for (int i = x0; i < x1; i++){
		st7789_draw_pixel((uint16_t)i, (uint16_t)y, color);
		if (D > 0){
			y = y + yi;
			D = D + (2 * (dy - dx));
		} else {
			D = D + 2 * dy;
		}
	}
}


void st7789_draw_plasma(void){
	// Set Address window
	st7789_set_address_window(0, 0, ST7789_WIDTH - 1, ST7789_HEIGHT - 1);
/*	static const uint16_t colors[] = {0x0882, 0x1946, 0x4A92, 0x9D16,
				0xFFDE, 0xEA28, 0xFB82, 0xFCE1,
				0xFE62, 0x0DD0, 0x3693, 0x05BA,
				0x3C1F, 0x633E, 0xAA9E, 0xEA53 };*/
	// sinf() works with literals but hangs on using loop variables as params
	// It works with literals because the value is being computed at run time, constant folding
	// we are trying to compute sins at runtime. May need to use lookup table.

	for (uint16_t i = 0; i < ST7789_HEIGHT; i++){
		for (uint16_t j = 0; j < ST7789_WIDTH; j++){
			//uint16_t color = (uint16_t)(32767.5f + (32767.5f * sinf(j / 128.0f)));
	//uint16_t color = (uint16_t)(32767.5f + (32767.5f * sinf((i + j) / 128.0f)));
//uint16_t color = (uint16_t)(32767.5f + (32767.5f * sinf((float)sqrt((j - ST7789_WIDTH / 2.0f) * (j - ST7789_WIDTH / 2.0f) + (i - ST7789_HEIGHT / 2.0f) * (i - ST7789_HEIGHT / 2.0f)) / 128.0f)));
			uint16_t color = (uint16_t)(32767.5f + (32767.5f * sinf(j / 8.0f)) + 32767.5f + (32767.5f * sinf(i / 8.0f))) / 2;
			uint8_t pixel[] = {(uint8_t)(color >> 8), (uint8_t)(color & 0xff)};
			st7789_send_data(pixel, sizeof(pixel));
		}

	}
}
