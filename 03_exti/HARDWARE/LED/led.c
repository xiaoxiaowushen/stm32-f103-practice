#include "stm32f10x.h"
#include "led.h"

void LED_Init(void)
{
    GPIO_InitTypeDef s;

    RCC_APB2PeriphClockCmd(
        RCC_APB2Periph_GPIOB |
        RCC_APB2Periph_GPIOD, ENABLE
    );

    s.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    s.GPIO_Mode = GPIO_Mode_Out_PP;
    s.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &s);

    s.GPIO_Pin = GPIO_Pin_8;
    GPIO_Init(GPIOD, &s);

    // 默认关闭三个LED
    GPIO_SetBits(GPIOB, GPIO_Pin_6 | GPIO_Pin_7);
    GPIO_SetBits(GPIOD, GPIO_Pin_8);
}

// LED1：PB6
void LED1_On(void)
{
    GPIO_ResetBits(GPIOB, GPIO_Pin_6);
}

void LED1_Off(void)
{
    GPIO_SetBits(GPIOB, GPIO_Pin_6);
}

// LED2：PB7
void LED2_On(void)
{
    GPIO_ResetBits(GPIOB, GPIO_Pin_7);
}

void LED2_Off(void)
{
    GPIO_SetBits(GPIOB, GPIO_Pin_7);
}

// LED3：PD8
void LED3_On(void)
{
    GPIO_ResetBits(GPIOD, GPIO_Pin_8);
}

void LED3_Off(void)
{
    GPIO_SetBits(GPIOD, GPIO_Pin_8);
}

void LED1_Toggle(void)
{
    if(GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_6) == 0)
    {
        LED1_Off();
    }
    else
    {
        LED1_On();
    }
}

void LED2_Toggle(void)
{
    if(GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_7) == 0)
    {
        LED2_Off();
    }
    else
    {
        LED2_On();
    }
}

void LED3_Toggle(void)
{
    if(GPIO_ReadOutputDataBit(GPIOD, GPIO_Pin_8) == 0)
    {
        LED3_Off();
    }
    else
    {
        LED3_On();
    }
}
