#include "gpio.h"
#include "math.h"
#include "usart.h"
#include "spi.h"
#include "st7789.h"
#include <stdio.h>
#include <inttypes.h>

#define dist(a, b, c, d) (float)sqrt(((a - c) * (a - c) + (b - d) * (b - d)))

#define FREQ 16000000 // System Clock Frequency	
#define SIZE(x) ((sizeof(x)) / (sizeof(x[0])))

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

	uint32_t timer = 0, period = 1000;
	for(;;) {
		while(timer_expired(&timer, period, s_ticks)) {
			static bool on;
			gpio_write(GPIOB, GPIO_BSRR_BS14, on);
			on = !on;
			st7789_set_address_window(0, 0, ST7789_WIDTH - 1, ST7789_HEIGHT - 1);

		for (uint16_t y = 0; y < ST7789_HEIGHT; y++){
			for (uint16_t x = 0; x < ST7789_WIDTH; x++){
				float value = sinf(dist(x + s_ticks, y, 128.0f, 128.0f) / 8.0f) 
				+ sinf(dist(x, y, 64.0f, 64.0f) / 8.0f)
				+ sinf(dist(x, y + s_ticks / 7, 192.0f, 64.0f)/ 7.0f)
				+ sinf(dist(x, y , 192.0f, 100.0f) / 8.0f);

				uint16_t color = (uint16_t)(4.0f + value) * 128;
				uint8_t pixel[] = {(uint8_t)(color >> 8), (uint8_t)(color & 0xff)};
				st7789_send_data(pixel, sizeof(pixel));
			}
		}
		}
	}
	return 0;
}
