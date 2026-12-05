#include "stm32f10x.h"
#include "led.h"
#include "delay.h"
#include "key.h"
#include "usart.h"
#include "iwdg.h"

int main(void)
{
    LED_Init();
    KEY_Init();
    delay_init();
    uart_init(9600);
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

		printf("---- 系统上电/复位 ----\r\n");
		
    delay_ms(300);   //上电先延时，方便观察
    IWDG_Init(4, 625);

    while(1)
    {
        if(GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_13) == 0)
        {
            IWDG_Feed();
        }
        delay_ms(10);
    }
}
