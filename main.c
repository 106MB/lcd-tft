#include "gpio.h"
#include "math.h"
#include "usart.h"
#include "spi.h"
#include "st7789.h"
#include <stdio.h>
#include <inttypes.h>
#include <math.h>

#define dist(a, b, c, d) (float)sqrt(((a - c) * (a - c) + (b - d) * (b - d)))

#define SIZE(x) ((sizeof(x)) / (sizeof(x[0])))
uint8_t palette[256];
uint8_t plasma[ST7789_HEIGHT][ST7789_WIDTH];
uint8_t buffer[ST7789_HEIGHT][ST7789_WIDTH];





struct ColorHSV {
	uint8_t h;
	uint8_t s;
	uint8_t v;

};

// Convert HSV to RGB
uint8_t HSVtoRGB(struct ColorHSV *colorHSV) {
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
	uint8_t color = 0;
	color |= ((uint8_t) (128.0f + 128.0f * sinf(3.1415f * (float)r / 32.0f))) << 11;
	color |= ((uint8_t) (128.0f + 128.0f * sinf(3.1415f * (float)g / 64.0f))) << 5;
	color |= ((uint8_t) (128.0f + 128.0f * sinf(3.1415f * (float)b / 128.0f)));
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

// Setting up clocks
#define BIT(x) (1UL << (x))
enum {APB1_PRE = 5 /*AHB clock / 4*/, APB2_PRE = 4 /* AHB clock / 2*/};
enum {PLL_HSI = 16, PLL_M = 8, PLL_N = 180, PLL_P = 2};
#define  SYS_FREQUENCY ((PLL_HSI * PLL_N / PLL_M / PLL_P) * 1000000)
#define FLASH_LATENCY 5

uint32_t SystemCoreClock = SYS_FREQUENCY;
#define FREQ 16000000

void SystemInit(void) {
	SCB->CPACR |= ((3UL << 10*2) | (3UL << 11*2)); 	// Enable FPU
	
	FLASH->ACR |= FLASH_LATENCY | BIT(8) | BIT(9);
	RCC->PLLCFGR &= ~((BIT(17) - 1));		// Clear PLL multipliers
	RCC->PLLCFGR |= (((PLL_P - 2) / 2) & 3) << 16;	// Set PLL_P
	RCC->PLLCFGR |= PLL_M | (PLL_N << 6);		// Set PLL_M and PLL_N
	RCC->CR |= BIT(24);				// Enable PLL
	while ((RCC->CR & BIT(25)) == 0) spin(1);	// Wait until done
	RCC->CFGR = (APB1_PRE << 10) | (APB2_PRE << 13);// Set prescalers
	RCC->CFGR |= 2;					// Set clock source
	while ((RCC->CFGR & 12) == 0) spin(1);		// Wait until done
	

	SysTick_Config(FREQ / 1000); 	// 1ms interval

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
	for (uint32_t y = 0; y < ST7789_HEIGHT; y++){
		for (uint32_t x = 0; x < ST7789_WIDTH; x++){
			uint8_t color = (uint8_t)((
					128.0f + (128.0f * sinf((float) x / 8.0f))
					+ 128.0f + (128.0f * sinf((float) y / 8.0f))
					) / 2.0f);
				plasma[y][x] = color;
		}
	}

	uint32_t timer = 0, period = 100;
	uint16_t palette_shift;
	for(;;) {
		while(timer_expired(&timer, period, s_ticks)) {
			static bool on;
			gpio_write(GPIOB, GPIO_BSRR_BS14, on);
			on = !on;

			palette_shift = (uint16_t)(s_ticks / 100);
			st7789_set_address_window(0, 0, (ST7789_WIDTH - 1), (ST7789_HEIGHT - 1));
			for (uint32_t y = 0; y < ST7789_HEIGHT; y++){
				for (uint32_t x = 0; x < ST7789_WIDTH; x++){
					buffer[y][x] = palette[(plasma[y][x] + palette_shift) % 256];
					
					uint8_t pixel[] = {(uint8_t)(buffer[y][x]), (uint8_t)(buffer[y][x])};
					st7789_send_data(pixel, sizeof(pixel));
				}
			}
			

			}
		}
		
	return 0;
}
