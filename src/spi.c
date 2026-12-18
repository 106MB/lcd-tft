#include "spi.h"
#include "gpio.h"

static inline void spin(volatile uint32_t count) {
	while (count--) asm("nop");
}

void spi_transmit_data(uint8_t *buf, size_t buf_size){
	// Enable SPI before transmission
	SPI1->CR1 |= SPI_CR1_SPE;

	// Start transmission
	for (size_t i = 0; i < buf_size; i++){
		// Wait for transmission to end before next byte
		while ((SPI1->SR & SPI_SR_TXE) == 0) spin(1);

		SPI1->DR = buf[i];
	}
	// Wait for tranmission and busy signal to end before disabling SPI	
	while ((SPI1->SR & SPI_SR_TXE) == 0) spin(1);
	while (SPI1->SR & SPI_SR_BSY) spin(1);

	// Clear read overrun flags
	volatile uint32_t clear_flag = SPI1->DR;
	clear_flag = SPI1->SR;
	(void) clear_flag;

	// Disable SPI after transmission
	SPI1->CR1 &= ~(SPI_CR1_SPE);

}

void spi_init(void) {
	// TODO
	
	// Configuring the SPI in master mode
	// PA4 = NSS, PA5 = SPI1_SCK
	// PA6 = SPI1_MISO (unused), PA7 = SPI1_MOSI
	// PD14 = GPIOD D/C, PD15 = GPIOD Reset

	// Clock GPIOA and GPIOD
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;

	// Set PA4, PA5, PA7 to alternate function mode
	// Use AFR register to set SPI alternate function
	// SPI alternate function is AF5, according to datasheet
	gpio_set_mode(GPIOA, GPIO_MODER_MODER4, GPIO_MODER_MODER4_1);
	gpio_set_mode(GPIOA, GPIO_MODER_MODER5, GPIO_MODER_MODER5_1);
	gpio_set_mode(GPIOA, GPIO_MODER_MODER7, GPIO_MODER_MODER7_1);

	// Set Alternate function AF5
	gpio_set_afl(GPIOA, GPIO_AFRL_AFSEL4, (5UL << GPIO_AFRL_AFSEL4_Pos));
	gpio_set_afl(GPIOA, GPIO_AFRL_AFSEL5, (5UL << GPIO_AFRL_AFSEL5_Pos));
	gpio_set_afl(GPIOA, GPIO_AFRL_AFSEL7, (5UL << GPIO_AFRL_AFSEL7_Pos));

	// Set PD14, PD15 to output mode
	gpio_set_mode(GPIOD, GPIO_MODER_MODER14,GPIO_MODER_MODER14_0);
	gpio_set_mode(GPIOD, GPIO_MODER_MODER15,GPIO_MODER_MODER15_0);

	// Clock SPI1 peripheral found on APB2 bus
	RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;

	// 0. Disable SPI
	SPI1->CR1 &= ~(SPI_CR1_SPE);
	
	// 1. Define serial clock baud rate
	//	Using Default prescaler Core_Freq/2
	// UPDATE
	// Raising SystemClockFreq, need to alter prescaler to Freq/4
	SPI1->CR1 |= SPI_CR1_BR_0;

	// 2. Define SPI mode with CPOL and CPHA
	//	Using Default SPI Mode 0: CPOL = 0, CPHA = 0

	// 3. Select data frame format
	//	Using default 8-bit data frame format for command and data transfer
	//		It is possible to use 8-bit dff for commands and switch to 16-bit dff
	// 		before enabling the peripheral and transferring 16-bit data frames

	// 4. Define MSB or LSB frame format
	//	Using default MSB data frame transfer

	// 5. Select NSS software or hardware
	//	Using hardware GPIO pin for chip select
	//	Setting SSOE = 1 will automatically pull down CS line when a transfer is initiated
	//	and the MCU is in master mode
	SPI1->CR2 |= SPI_CR2_SSOE;

	// 6. Select default or TI frame format
	//	Using default frame format

	// 7. Set SPI to master mode
	SPI1->CR1 |= SPI_CR1_MSTR;
}
