#include "st7789.h"
#include "gpio.h"
#include "spi.h"

#define DC_HIGH	GPIOD->BSRR = GPIO_BSRR_BS14
#define DC_LOW 	GPIOD->BSRR = GPIO_BSRR_BR14
#define RST_HIGH GPIOD->BSRR = GPIO_BSRR_BS15
#define RST_LOW	GPIOD->BSRR = GPIO_BSRR_BR15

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

void init_st7789(void){
	// PD14 = GPIOD D/C, PD15 = GPIOD Reset

	// Clock GPIOD	
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOD;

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
	RST_LOW
	spin(200);
	RST_HIGH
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
	st7789_send_command(ST7789_IDMOFF);
	st7789_send_command(ST7789_NORON);
	st7789_send_command(ST7789_DISPON);
	spin(100);

	// Fill Screen with Color
	st7789_fill_color(COLOR);

	//TODO 
	// WRITE draw_pixel
	// Write fill_color using draw pixel
}
