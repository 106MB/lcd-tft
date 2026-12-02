#include "usart.h"

#define FREQ 16000000 // System Clock Frequency

static inline void spin(volatile uint32_t count) {
	while (count--) asm("nop");
}

void usart_init(USART_TypeDef *usart, uint32_t baud) {
	usart->CR1 = 0; // Init control register
	usart->BRR = FREQ / baud; // Set baud rate
	usart->CR1 |= USART_CR1_UE | USART_CR1_TE | USART_CR1_RE; // Enable UE, TE, RE
}

void usart_write_byte(USART_TypeDef *usart, uint8_t byte) {
	usart->DR = byte;
	while ((usart->SR & USART_SR_TXE) == 0) { 
		spin(1); // Wait until transmission ends
	}	
}

void usart_write_buf(USART_TypeDef *usart, char *buf, size_t len) {
	while (len-- > 0) {
		usart_write_byte(usart, *buf++);
	}
}
