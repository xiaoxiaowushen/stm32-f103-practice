#include "timer.h"

void TIM2_Init(void)
{
	
	TIM_TimeBaseInitTypeDef t;
	NVIC_InitTypeDef n;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	t.TIM_Prescaler = 7199;//预分频值
	t.TIM_Period = 9 ;//预重装值
	t.TIM_CounterMode = TIM_CounterMode_Up;//计数模式
	t.TIM_ClockDivision = TIM_CKD_DIV1;//时钟分频
	t.TIM_RepetitionCounter = 0;//重复计数器
	
	TIM_TimeBaseInit(TIM2, &t);
	TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	n.NVIC_IRQChannel = TIM2_IRQn;//选择中断通道
	n.NVIC_IRQChannelPreemptionPriority = 1;//抢占优先级
	n.NVIC_IRQChannelSubPriority = 1;//响应优先级
	n.NVIC_IRQChannelCmd = ENABLE;//是否使能中断通道
	
	NVIC_Init(&n);
	TIM_Cmd(TIM2, ENABLE);
}
