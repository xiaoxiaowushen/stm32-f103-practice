#include "stm32f10x.h"
#include "sys.h"
#include "delay.h"
#include "led.h"
#include "key.h"
#include "lcd.h"
#include "adc.h"
#include "dma.h"
#include "usart.h"

int main(void)
{
    u8 i;
    u16 adcx = 0;
    u32 sum = 0;
    float temp = 0;

    // 外设初始化
    delay_init();
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
		uart_init(115200);

    LED_Init();
    KEY_Init();
    LCD_Init();

    // DMA与ADC初始化
    DMA_Config();
    My_Adc_Init();

    // LCD界面初始化
    POINT_COLOR = RED;

    LCD_ShowString(30, 50, 200, 16, 16, "STM32 DMA TEST");
    LCD_ShowString(30, 80, 200, 16, 16, "ADC + DMA");

    POINT_COLOR = BLUE;

    LCD_ShowString(30, 130, 200, 16, 16, "ADC_VAL:");
    LCD_ShowString(30, 150, 200, 16, 16, "Voltage:");
    LCD_ShowString(164, 150, 16, 16, 16, ".");
    LCD_ShowString(196, 150, 16, 16, 16, "V");

    // 启动ADC连续转换，仅执行一次
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);

    while(1)
    {
        // 等待DMA完成一轮数据搬运
        while(DMA_GetFlagStatus(DMA1_FLAG_TC1) == RESET);

        DMA_ClearFlag(DMA1_FLAG_TC1);

        // 计算10次采样的平均值
        sum = 0;

        for(i = 0; i < 10; i++)
        {
            sum += ADC_Buffer[i];
        }

        adcx = sum / 10;

        // 显示ADC原始采样值
        LCD_ShowNum(156, 130, adcx, 4, 16);

        // ADC采样值转换为电压
        temp = (float)adcx * (3.3f / 4096);

        // 显示电压整数部分
        adcx = (u16)temp;
        LCD_ShowNum(156, 150, adcx, 1, 16);

        // 显示电压小数部分
        temp -= adcx;
        temp *= 1000;

        LCD_ShowxNum(172, 150, (u16)temp, 3, 16, 0x80);

        // LED运行状态指示
        LED0 = !LED0;

        // 控制LCD刷新频率
        delay_ms(250);
    }
}
