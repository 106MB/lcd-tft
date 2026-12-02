#ifndef GPIO_H
#define GPIO_H

#include "stm32f429xx.h"
#include <stdbool.h>

/** 
 * @brief 
 * 	Toggle state of GPIO pin on and off 
 * 
 * @param bank
 * 	Address of bank 
 *
 * @parm pin
 * 	Pin to be toggled
 *
 * @param val
 * 	Toggle state of pin	
 */
void gpio_write(GPIO_TypeDef *bank, uint32_t pin, bool val);

/**
 * @brief 
 * 	Set Mode of GPIO pin 
 *
 * @param bank
 * 	Address of bank 
 *
 * @parm pin
 * 	Pin to be toggled
 *
 * @param mode
 * 	Mode to be set
 */
void gpio_set_mode(GPIO_TypeDef *bank, uint32_t pin, uint32_t mode);

/**
 * @brief 
 * 	Set alternate function of GPIO pin in lower register
 *
 * @param bank
 * 	Address of bank 
 *
 * @parm pin
 * 	Pin to be toggled
 *
 * @param af_num
 * 	Alternate Function of pin, defined in datasheet	
 */
void gpio_set_afl(GPIO_TypeDef *bank, uint32_t pin, uint32_t af_num);

/**
 * @brief 
 * 	Set alternate function of GPIO pin in higher register
 *
 * @param bank
 * 	Address of bank 
 *
 * @parm pin
 * 	Pin to be toggled
 *
 * @param af_num
 * 	Alternate Function of pin, defined in datasheet	
 */
void gpio_set_afh(GPIO_TypeDef *bank, uint32_t pin, uint32_t af_num);

/**
 * @brief 
 * 	Enable pullup or pulldown resistors
 *
 * @param bank
 * 	Address of bank 
 *
 * @parm pin
 * 	Pin to be toggled
 *
 * @param pupd_num
 * 	Mask to set pullup or pulldown. _0 for pull-up, _1 for pull-down
 */
void gpio_set_pupd(GPIO_TypeDef *bank, uint32_t pin, uint32_t pupd_num);

/**
 * @brief 
 * 	Enable output type of gpio pin, push-pull or open-drain
 *
 * @param bank
 * 	Address of bank 
 *
 * @parm pin
 * 	Pin to be toggled
 *
 * @param otype_num
 * 	Output mode, 0 = pushpull, 1 = open-drain
 */
void gpio_set_otype(GPIO_TypeDef *bank, uint32_t pin);
#endif // GPIO_H


