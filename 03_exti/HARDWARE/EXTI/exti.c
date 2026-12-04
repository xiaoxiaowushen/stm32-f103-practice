#include "stm32f10x.h"
#include "exti.h"
#include "stm32f10x.h"
#include "led.h"

volatile uint8_t key_flag = 0;

void MY_EXTI_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 1. 开启 GPIOE 和 AFIO 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE |
                           RCC_APB2Periph_AFIO, ENABLE);

    // 2. PE13、PE14、PE15 配置为上拉输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 |
                                  GPIO_Pin_14 |
                                  GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOE, &GPIO_InitStructure);

    // 3. GPIO 引脚映射到 EXTI 线路
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOE, GPIO_PinSource13);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOE, GPIO_PinSource14);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOE, GPIO_PinSource15);

    // 4. 配置 EXTI13、14、15
    EXTI_InitStructure.EXTI_Line = EXTI_Line13 |
                                   EXTI_Line14 |
                                   EXTI_Line15;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    // 5. 配置 NVIC（三个线路共用一个中断通道）
    NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

void EXTI15_10_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line13) != RESET)
    {
        // PE13 按键触发
				key_flag = 1;
        EXTI_ClearITPendingBit(EXTI_Line13);
    }

    if(EXTI_GetITStatus(EXTI_Line14) != RESET)
    {
        // PE14 按键触发
				key_flag = 2;
        EXTI_ClearITPendingBit(EXTI_Line14);
    }

    if(EXTI_GetITStatus(EXTI_Line15) != RESET)
    {
        // PE15 按键触发
				key_flag = 3;
        EXTI_ClearITPendingBit(EXTI_Line15);
    }
}
