#include "st7789.h"
#include "gpio.h"
#include "spi.h"

#define SIZE_OF ((x / x[0]))

static inline void spin(volatile uint32_t count) {
	while (count--) asm("nop");
}

// TODO
// Write send data commands and st7789 init function
// write function to write one pixel
// write function to fill screen with color using send pixel
