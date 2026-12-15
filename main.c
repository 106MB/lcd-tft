#include "gpio.h"
#include "math.h"
#include "usart.h"
#include "spi.h"
#include "st7789.h"
#include <stdio.h>
#include <inttypes.h>
#include <math.h>

#define dist(a, b, c, d) (float)sqrt(((a - c) * (a - c) + (b - d) * (b - d)))

#define FREQ 16000000 // System Clock Frequency	
#define SIZE(x) ((sizeof(x)) / (sizeof(x[0])))
uint16_t palette[256];
uint16_t plasma[ST7789_HEIGHT / 2][ST7789_WIDTH / 2];
uint16_t buffer[ST7789_HEIGHT / 2][ST7789_WIDTH / 2];


struct ColorHSV {
	uint8_t h;
	uint8_t s;
	uint8_t v;

};

// Convert HSV to RGB
uint16_t HSVtoRGB(struct ColorHSV *colorHSV) {
	float r, g, b, h, s, v; // this function works with floats between 0 and 1
	r = 0;
	g = 0;
	b = 0;
	h = colorHSV->h / 256.0f;
	s = colorHSV->s / 256.0f;
	v = colorHSV->v / 256.0f;

	// If saturation is 0, the color is a shade of gray
	if (s == 0) r = g = b = v;

	// If saturation > 0 more complex calculations are needed
	else {
		float f, p, q, t;
		uint32_t i;
		h *= 6; // to bring hue to a number between 0 and 6, better for the calculations
		i = (uint16_t)(floor(h));
		f = h - (float)i; // the fractional part of h
		p = v * (1 - s);
		q = v * (1 - (s * f));
		t = v * (1 - (s * (1 - f)));

		switch(i) {
			case 0:
				r = v; g = t; b = p; break;
			case 1:
				r = q; g = v; b = p; break;
			case 2:
				r = p; g = v; b = t; break;
			case 3:	
				r = p; g = q; b = v; break;
			case 4:
				r = t; g = p; b = v; break;
			case 5:
				r = v; g = p; b = q; break;
		}


	}
	// Convert RGB values to RGB565 
	r *= 32.0f;
	b *= 64.0f;
	g *= 32.0f;

	// Encode rgb values into 16-bit representation
	uint16_t color = 0;
	color |= ((uint16_t) (128.0f + 128.0f * sinf(3.1415f * (float)r / 32.0f))) << 11;
	color |= ((uint16_t) (128.0f + 128.0f * sinf(3.1415f * (float)g / 64.0f))) << 5;
	color |= ((uint16_t) (128.0f + 128.0f * sinf(3.1415f * (float)b / 128.0f)));
	return color;

}


static inline void spin(volatile uint32_t count) {
	while (count--) asm("nop");
}

volatile uint32_t s_ticks;
void SysTick_Handler(void) {
	s_ticks++;
}

static inline bool timer_expired(uint32_t *t, uint32_t prd, volatile uint32_t now) {
	if ((now + prd) < *t) *t = 0; // Timer Wrapped
	if (*t == 0) *t = now + prd;  // Reset Timer
	if (*t > now) return false; // Timer not expired
	*t = (now - *t > prd) ? now + prd : *t + prd; // Timer Expired	
	return true;
}

void SystemInit(void) {
	SysTick_Config(FREQ / 1000); // 1ms interval

	SCB->CPACR |= ((3UL << 10*2) | (3UL << 11*2)); // Enable FPU
}

int main(void) {
	// Clock GPIOB for LED 
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
	
	// Set GPIOB_14 to output mode
	gpio_set_mode(GPIOB, GPIO_MODER_MODER14, GPIO_MODER_MODE14_0);

	// Initialize SPI
	spi_init();

	// Initialize ST7789
	st7789_init();

	// Generate Palette
	for (uint32_t x = 0; x < 256; x++) {
		struct ColorHSV colorHSV = {(uint8_t)x, 255, 255};
		palette[x] = HSVtoRGB(&colorHSV);
	}

	// generate the plasma once
	for (uint32_t y = 0; y < ST7789_HEIGHT / 2; y++){
		for (uint32_t x = 0; x < ST7789_WIDTH / 2; x++){
			uint16_t color = (uint16_t)((
					32767.5f + (32767.5f * sinf((float) x / 8.0f))
					+ 32767.5f + (32767.5f * sinf((float) y / 8.0f))
					) / 2.0f);
				plasma[y][x] = color;
		}
	}

	uint32_t timer = 0, period = 200;
	uint16_t palette_shift;
	for(;;) {
		while(timer_expired(&timer, period, s_ticks)) {
			static bool on;
			gpio_write(GPIOB, GPIO_BSRR_BS14, on);
			on = !on;

			palette_shift = (uint16_t)(s_ticks / 10U);
			st7789_set_address_window(0, 0, (ST7789_WIDTH - 1)/2, (ST7789_HEIGHT - 1)/2);
			for (uint32_t y = 0; y < ST7789_HEIGHT / 2; y++){
				for (uint32_t x = 0; x < ST7789_WIDTH / 2; x++){
					buffer[y][x] = palette[(plasma[y][x] + palette_shift) % 128];
					
					uint8_t pixel[] = {(uint8_t)(buffer[y][x] >> 8), (uint8_t)(buffer[y][x] & 0xff)};
					st7789_send_data(pixel, sizeof(pixel));
				}
			}
			

			}
		}
		
	return 0;
}
