#include "gpio.h"
#include "math.h"
#include "usart.h"
#include "spi.h"
#include "st7789.h"
#include <stdio.h>
#include <inttypes.h>
#include <math.h>
#include "graphics.h"

#define dist(a, b, c, d) (float)sqrt(((a - c) * (a - c) + (b - d) * (b - d)))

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

	// Generate Static Plasma into global plasma buffer
	generate_plasma();

	uint32_t timer = 0, period = 100;
	for(;;) {
		while(timer_expired(&timer, period, s_ticks)) {
			static bool on;
			gpio_write(GPIOB, GPIO_BSRR_BS14, on);
			on = !on;

			animate_plasma((uint16_t)(s_ticks / 100UL));

			}
		}
		
	return 0;
}
