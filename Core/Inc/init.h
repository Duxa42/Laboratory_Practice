#ifndef INIT_H
#define INIT_H

#include <stdint.h>
#include "stm32f4xx.h"

//Собственные директивы и макросы для 2-го светодиода (PB7)
#define MY_GPIOB_MODER      (*(uint32_t*)(0x40020400UL + 0x00UL))
#define MY_GPIOB_OTYPER     (*(uint32_t*)(0x40020400UL + 0x04UL))
#define MY_GPIOB_OSPEEDR    (*(uint32_t*)(0x40020400UL + 0x08UL))
#define MY_GPIOB_PUPDR      (*(uint32_t*)(0x40020400UL + 0x0CUL))
#define MY_GPIOB_BSRR       (*(uint32_t*)(0x40020400UL + 0x18UL))

#define MY_PIN7_MODE_OUT    0x4000UL
#define MY_PIN7_OTYPE_MASK  0x0080UL
#define MY_PIN7_SPEED_MID   0x4000UL
#define MY_PIN7_PUPDR_MASK  0xC000UL
#define MY_PIN7_BSRR_SET    0x00000080UL
#define MY_PIN7_BSRR_RESET  0x00800000UL

#define MY_SET_BIT(REG, BIT)    ((REG) |= (BIT))
#define MY_CLEAR_BIT(REG, BIT)  ((REG) &= ~(BIT))

//Прототипы функций
void GPIO_Ini(void);

#endif

