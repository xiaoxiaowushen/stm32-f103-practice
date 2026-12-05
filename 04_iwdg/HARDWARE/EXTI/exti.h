#ifndef __EXTI_H
#define __EXTI_H

#include "stm32f10x.h"

void MY_EXTI_Init(void);
void EXTI15_10_IRQHandler(void);

extern volatile uint8_t key_flag;

#endif
