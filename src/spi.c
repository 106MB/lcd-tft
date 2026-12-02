#include "spi.h"
#include "gpio.h"
#include <inttypes.h>

static inline void spin(volatile uint32_t count) {
	while (count--) asm("nop");
}

void spi_init(void) {
	// TODO
	// Follow STM32F429 reference manual on how to init SPI properly	
	// Create function that sends data from MOSI
	// MISO is not being used right now
}
