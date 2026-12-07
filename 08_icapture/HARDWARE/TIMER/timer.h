#ifndef __TIMER_H
#define __TIMER_H

void TIM1_PWM_Init(uint16_t arr, uint16_t psc);
void TIM2_Cap_Init(uint16_t arr, uint16_t psc);
void TIM2_IRQHandler(void);

#endif
