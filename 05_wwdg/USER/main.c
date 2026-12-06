#include <stdio.h>
#include "stm32f10x.h"
#include "misc.h"
#include "led.h"
#include "delay.h"
#include "usart.h"
#include "wwdg.h"


int main(void)
{
    delay_init();
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    uart_init(9600);
    LED_Init();

    LED_Off();   // PB6 拉低，和你原来 LED0=0 对应

    delay_ms(300);
    WWDG_Init(0X7F, 0X5F, WWDG_Prescaler_8);

    while(1)
    {
        
    }
}
