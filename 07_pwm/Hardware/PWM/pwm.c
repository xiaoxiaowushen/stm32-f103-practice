#include "pwm.h"
#include "led.h"

void TIM1_PWM_Init(uint16_t arr, uint16_t psc)
{
    GPIO_InitTypeDef s;
    TIM_TimeBaseInitTypeDef t;
    TIM_OCInitTypeDef o;

    // 1. 开启时钟
    RCC_APB2PeriphClockCmd(
        RCC_APB2Periph_GPIOA | RCC_APB2Periph_TIM1,
        ENABLE
    );

    // 2. 配置 GPIO：PA8 = TIM1_CH1
    GPIO_StructInit(&s);

    s.GPIO_Pin = GPIO_Pin_8;
    s.GPIO_Mode = GPIO_Mode_AF_PP;
    s.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_Init(GPIOA, &s);

    // 3. 配置定时器基础参数
    TIM_TimeBaseStructInit(&t);

    t.TIM_Period = arr;
    t.TIM_Prescaler = psc;
    t.TIM_ClockDivision = TIM_CKD_DIV1;
    t.TIM_CounterMode = TIM_CounterMode_Up;
    t.TIM_RepetitionCounter = 0;

    TIM_TimeBaseInit(TIM1, &t);

    // 4. 配置 OC1 输出比较
    TIM_OCStructInit(&o);

    o.TIM_OCMode = TIM_OCMode_PWM2;
    o.TIM_OutputState = TIM_OutputState_Enable;
    o.TIM_Pulse = arr / 2;
    o.TIM_OCPolarity = TIM_OCPolarity_High;

    TIM_OC1Init(TIM1, &o);

    // 5. 开启预装载
    TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(TIM1, ENABLE);

    // 6. 开启高级定时器主输出
    TIM_CtrlPWMOutputs(TIM1, ENABLE);

    // 7. 启动定时器
    TIM_Cmd(TIM1, ENABLE);
}
