#ifndef USART_H
#define USART_H

#include "stm32f429xx.h"
#include <stddef.h>

/**
 * @brief
 * 	Write byte to device 
 * @param usart	
 * 	USART peripheral to transmit from
 * @param byte
 * 	Byte to transmit
 */
void usart_write_byte(USART_TypeDef *usart, uint8_t byte);

/**
 * @brief
 * 	Write buffer using usart_write_byte()
 * @param usart
 * 	USART peripheral to transmit from
 * @param buf
 * 	Buffer to write
 * @param len
 * 	Length of buffer
 */
void usart_write_buf(USART_TypeDef *usart, char *buf, size_t len);

/**
 * @brief
 * 	Initialize USART peripheral
 * @param usart
 * 	USART peripheral to initialize
 * @param baud
 * 	Baud rate to set transmission to
 */
void usart_init(USART_TypeDef *usart, uint32_t baud);

#endif // USART_H
