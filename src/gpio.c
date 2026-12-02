#include "gpio.h"

void gpio_write(GPIO_TypeDef *bank, uint32_t pin, bool val) {
	bank->BSRR = pin << (val ? 0 : 16);
}

void gpio_set_mode(GPIO_TypeDef *bank, uint32_t pin, uint32_t mode) {
	bank->MODER &= ~(pin);
	bank->MODER |= mode; 
}

void gpio_set_afl(GPIO_TypeDef *bank, uint32_t pin, uint32_t af_num) {
	bank->AFR[0] &= ~(pin);
	bank->AFR[0] |= af_num;
}

void gpio_set_afh(GPIO_TypeDef *bank, uint32_t pin, uint32_t af_num) {
	bank->AFR[1] &= ~(pin);
	bank->AFR[1] |= af_num; 
}

void gpio_set_pupd(GPIO_TypeDef *bank, uint32_t pin, uint32_t pupd_num) {
	bank->PUPDR &= ~(pin);
	bank->PUPDR |= pupd_num;
}

void gpio_set_otype(GPIO_TypeDef *bank, uint32_t pin)  {
	bank->OTYPER &= ~(pin);
	bank->OTYPER |= pin;
}
