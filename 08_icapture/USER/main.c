#include "stm32f10x.h"
#include "led.h"
#include "delay.h"
#include "sys.h"
#include "timer.h"
#include "usart.h"

extern u8  TIM2CH1_CAPTURE_STA;		//输入捕获状态		    				
extern u16	TIM2CH1_CAPTURE_VAL;	//输入捕获值
int main(void)
{
	u32 temp=0;
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	delay_init();
	uart_init(9600);
	LED_Init();
	TIM1_PWM_Init(899,0);
	TIM2_Cap_Init(0XFFFF,72-1);
	while(1)
	{
		delay_ms(10);
		TIM_SetCompare1(TIM1,TIM_GetCapture1(TIM1)+1);
		if(TIM_GetCapture1(TIM1)==300)TIM_SetCompare1(TIM1,0);
		if(TIM2CH1_CAPTURE_STA&0X80)
		{
			temp = TIM2CH1_CAPTURE_STA&0X3F;
			temp*=65536;
			temp+=TIM2CH1_CAPTURE_VAL;
			printf("HIGH:%d us\r\n",temp);
			TIM2CH1_CAPTURE_STA = 0;
		}
	}
}
