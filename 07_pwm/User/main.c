#include "stm32f10x.h"
#include "led.h"
#include "pwm.h"

void Delay_ms(uint32_t ms)
{
    uint32_t i, j;

    for(i = 0; i < ms; i++)
    {
        for(j = 0; j < 7200; j++)
        {
            ;
        }
    }
}

int main(void)
{
	uint16_t ccr=0;
	u8 dir = 1;
	LED_Init();
	TIM1_PWM_Init(999,71);
	
	while(1)
	{
		if(dir)ccr++;
		else ccr--;
		if(ccr>=999)dir = 0;
		if(ccr== 0)dir = 1;
		TIM_SetCompare1(TIM1,ccr);
		Delay_ms(10);
	}
}
