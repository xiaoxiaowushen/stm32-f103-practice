#include "stm32f10x.h"

volatile uint16_t TIM2_Count = 0;

void TIM2_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)
    {
      TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
			TIM2_Count++;
			
			if(TIM2_Count >= 500)
			{
				TIM2_Count = 0;
				GPIOB->ODR ^= GPIO_Pin_6;
			}
   }
}
