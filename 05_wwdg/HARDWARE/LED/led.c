#include "led.h"
#include "stm32f10x.h"

void LED_Init(void)
{
	GPIO_InitTypeDef s;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	s.GPIO_Pin = GPIO_Pin_6;
	s.GPIO_Mode = GPIO_Mode_Out_PP;
	s.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOB,&s);
	
	GPIO_ResetBits(GPIOB,GPIO_Pin_6);
	
}

void LED_On(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_6);
}

void LED_Off(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_6);
}
