#include <stdio.h>
#include "led.h"
#include "delay.h"
#include "usart.h"

int main(void)
{
	LED_Init();
	delay_init();
	uart_init(9600);
	
	printf("alive\n");
	while(1)
	{
		LED_On();
		delay_ms(200);
		LED_Off();
		delay_ms(200);
	}
}
