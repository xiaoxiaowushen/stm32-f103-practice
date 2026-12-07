#include <stdint.h>
#include "timer.h"
#include "led.h"
#include "usart.h"
#include "sys.h"

// TIM1 PWM 输出初始化
void TIM1_PWM_Init(uint16_t arr, uint16_t psc)
{
    GPIO_InitTypeDef g;
    TIM_TimeBaseInitTypeDef t;
    TIM_OCInitTypeDef o;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1 | RCC_APB2Periph_GPIOA, ENABLE);

    g.GPIO_Pin = GPIO_Pin_8;                 // PA8 = TIM1_CH1
    g.GPIO_Mode = GPIO_Mode_AF_PP;
    g.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &g);

    // 定时器基本配置
    t.TIM_Period = arr;
    t.TIM_Prescaler = psc;
    t.TIM_ClockDivision = TIM_CKD_DIV1;
    t.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM1, &t);

    // 输出比较配置
    o.TIM_OCMode = TIM_OCMode_PWM2;
    o.TIM_OutputState = TIM_OutputState_Enable;
    o.TIM_Pulse = 0;
    o.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OC1Init(TIM1, &o);

    TIM_CtrlPWMOutputs(TIM1, ENABLE);

    TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(TIM1, ENABLE);

    TIM_Cmd(TIM1, ENABLE);
}

// TIM2 输入捕获配置
TIM_ICInitTypeDef t2;

void TIM2_Cap_Init(uint16_t arr, uint16_t psc)
{
    GPIO_InitTypeDef g;
    TIM_TimeBaseInitTypeDef t;
    NVIC_InitTypeDef n;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // PA0 输入配置，对应 TIM2_CH1
    g.GPIO_Pin = GPIO_Pin_0;
    g.GPIO_Mode = GPIO_Mode_IPD;
    GPIO_Init(GPIOA, &g);
    GPIO_ResetBits(GPIOA, GPIO_Pin_0);

    // TIM2 基本配置
    t.TIM_Period = arr;
    t.TIM_Prescaler = psc;
    t.TIM_ClockDivision = TIM_CKD_DIV1;
    t.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM2, &t);

    // TIM2 输入捕获配置
    t2.TIM_Channel = TIM_Channel_1;
    t2.TIM_ICPolarity = TIM_ICPolarity_Rising;
    t2.TIM_ICSelection = TIM_ICSelection_DirectTI;
    t2.TIM_ICPrescaler = TIM_ICPSC_DIV1;
    t2.TIM_ICFilter = 0x00;
    TIM_ICInit(TIM2, &t2);

    // NVIC 配置
    n.NVIC_IRQChannel = TIM2_IRQn;
    n.NVIC_IRQChannelPreemptionPriority = 2;
    n.NVIC_IRQChannelSubPriority = 0;
    n.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&n);

    // 开启更新中断和捕获中断
    TIM_ITConfig(TIM2, TIM_IT_Update | TIM_IT_CC1, ENABLE);

    TIM_Cmd(TIM2, ENABLE);
}

// 输入捕获状态变量
uint8_t TIM2CH1_CAPTURE_STA = 0;
uint16_t TIM2CH1_CAPTURE_VAL = 0;

// TIM2 中断服务函数
void TIM2_IRQHandler(void)
{
    if ((TIM2CH1_CAPTURE_STA & 0x80) == 0)
    {
        // 更新中断：处理计数器溢出
        if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)
        {
            if (TIM2CH1_CAPTURE_STA & 0x40)
            {
                if ((TIM2CH1_CAPTURE_STA & 0x3F) == 0x3F)
                {
                    TIM2CH1_CAPTURE_STA |= 0x80;
                    TIM2CH1_CAPTURE_VAL = 0xFFFF;
                }
                else
                {
                    TIM2CH1_CAPTURE_STA++;
                }
            }
        }

        // CH1 捕获中断
        if (TIM_GetITStatus(TIM2, TIM_IT_CC1) != RESET)
        {
            if (TIM2CH1_CAPTURE_STA & 0x40)
            {
                // 已经捕获到上升沿，现在捕获下降沿
                TIM2CH1_CAPTURE_STA |= 0x80;
                TIM2CH1_CAPTURE_VAL = TIM_GetCapture1(TIM2);

                TIM_OC1PolarityConfig(TIM2, TIM_ICPolarity_Rising);
            }
            else
            {
                // 第一次捕获：上升沿
                TIM2CH1_CAPTURE_STA = 0;
                TIM2CH1_CAPTURE_VAL = 0;

                TIM_SetCounter(TIM2, 0);

                TIM2CH1_CAPTURE_STA |= 0x40;

                // 切换为下降沿捕获
                TIM_OC1PolarityConfig(TIM2, TIM_ICPolarity_Falling);
            }
        }
    }

    // 清除中断标志位
    TIM_ClearITPendingBit(TIM2, TIM_IT_CC1 | TIM_IT_Update);
}
