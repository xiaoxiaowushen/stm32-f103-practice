#include "led.h"
#include "delay.h"
#include "sys.h"
#include "usart.h"
#include "lcd.h"
#include "adc.h"

int main(void)
{
	u16 adcx;
	float temp;
	delay_init();
	uart_init(9600);
	LED_Init();
	LCD_Init();
	My_Adc_Init();
	POINT_COLOR=BLUE;
	
	LCD_ShowString(60,50,200,16,16,"STM32RCT6");
	LCD_ShowString(60,70,200,16,16,"ADC TEST");
	LCD_ShowString(60,90,200,16,16,"ATO@ALIENTEK");
	LCD_ShowString(60,110,200,16,16,"Xiaoxiaowushen");
	//void LCD_ShowxNum(u16 x,u16 y,u32 num,u8 len,u8 size,u8 mode)
	
	POINT_COLOR = RED;
	LCD_ShowString(60,130,200,16,16,"ADC_CH1_VAL:");
	LCD_ShowString(60,150,200,16,16,"ADC_CH1_VOL:0.000V");
	
	while(1)
	{
		adcx=Get_Adc_Average(ADC_Channel_1,10);
		LCD_ShowNum(156,130,adcx,4,16);
		temp=(float)adcx*(3.3/4096);//ADC÷µ
		adcx = temp;
		LCD_ShowNum(156,150,adcx,1,16);//µÁ—π÷µ
		temp-=adcx;
		temp*=1000;
		LCD_ShowxNum(172,150,temp,3,16,0X80);
		LED0=!LED0;
		delay_ms(250);
	}
}
