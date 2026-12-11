#include "gpio.h"
#include "math.h"
#include "usart.h"
#include "spi.h"
#include "st7789.h"
#include <stdio.h>
#include <inttypes.h>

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
		}
	}
	return 0;
}
