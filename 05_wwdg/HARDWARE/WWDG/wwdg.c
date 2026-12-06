#include "stm32f10x.h"   // STM32F10 标准库主头
#include "misc.h"        // 包含 NVIC 相关定义和函数
#include "led.h"         // LED 函数声明
#include "wwdg.h"        // 本文件对应的头文件

u8 WWDG_CNT = 0x7f;     // 窗口看门狗初始计数值

/**
 * @brief 窗口看门狗初始化
 * @param tr 计数器初始值 范围 0x40 ~ 0x7F
 * @param wr 窗口比较值
 * @param fprer 预分频系数
 */
void WWDG_Init(u8 tr,u8 wr,u32 fprer)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_WWDG, ENABLE); // 开启 WWDG 时钟（挂在 APB1）
    WWDG_SetPrescaler(fprer);        // 设置 WWDG 时钟分频
    WWDG_SetWindowValue(wr);         // 设置窗口值，提前唤醒中断触发点
    WWDG_Enable(tr);                 // 启动看门狗，加载计数器初始值
    WWDG_ClearFlag();                // 清除提前唤醒中断标志
    WWDG_NVIC_Init();                // 配置 WWDG 中断
    WWDG_EnableIT();                 // 开启 WWDG 提前唤醒中断
}

/**
 * @brief 重加载 WWDG 计数器（喂狗）
 * @param cnt 要写入的计数值
 */
void WWDG_Set_Counter(u8 cnt)
{
    WWDG_Enable(cnt);
}

/**
 * @brief WWDG 中断优先级配置
 */
void WWDG_NVIC_Init(void)
{
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = WWDG_IRQn;          // 选择 WWDG 中断通道
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2; // 抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;        // 子优先级
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;            // 使能该中断
    NVIC_Init(&NVIC_InitStructure);
}

/**
 * @brief WWDG 中断服务函数，提前唤醒中断
 */
void WWDG_IRQHandler(void)
{
    static uint8_t led_flag = 0;   // 静态变量，用来保存灯状态，只初始化一次

    WWDG_SetCounter(0x7F);         // 喂狗，重置计数器，防止系统复位
    WWDG_ClearFlag();              // 清除中断标志，否则会一直进中断

    if(led_flag == 0)
    {
        LED_On();
        led_flag = 1;
    }
    else
    {
        LED_Off();
        led_flag = 0;
    }
}
