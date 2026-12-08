#ifndef SPI_H
#define SPI_H

#include "stm32f429xx.h"
#include "stddef.h"

/** @brief
  	Transmit serial data in 8-bit packets
@param buf
	Array of packets to be transmitted
@param buf_size
	Number of packets in the array
**/
void spi_transmit_data(uint8_t *buf, size_t buf_size);
/**
  @brief
  	Initialize SPI peripheral
**/
void spi_init(void);
#endif // SPI_H
