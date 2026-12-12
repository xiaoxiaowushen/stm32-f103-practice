#include "adc.h"
#include "delay.h"

void My_Adc_Init(void)
{
    ADC_InitTypeDef a;
    GPIO_InitTypeDef d;

    // 开启GPIOA和ADC1时钟
    RCC_APB2PeriphClockCmd(
        RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1,
        ENABLE
    );

    // ADC时钟：72MHz / 6 = 12MHz
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);

    // PA1模拟输入
    d.GPIO_Pin = GPIO_Pin_1;
    d.GPIO_Mode = GPIO_Mode_AIN;
    d.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &d);

    ADC_DeInit(ADC1);

    // ADC基本配置
    a.ADC_Mode = ADC_Mode_Independent;
    a.ADC_ScanConvMode = DISABLE;
    a.ADC_ContinuousConvMode = ENABLE;
    a.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
    a.ADC_DataAlign = ADC_DataAlign_Right;
    a.ADC_NbrOfChannel = 1;

    ADC_Init(ADC1, &a);

    // 配置规则转换通道
    ADC_RegularChannelConfig(
        ADC1,
        ADC_Channel_1,
        1,
        ADC_SampleTime_239Cycles5
    );

    // 使能ADC
    ADC_Cmd(ADC1, ENABLE);

    // 复位校准
    ADC_ResetCalibration(ADC1);
    while(ADC_GetResetCalibrationStatus(ADC1));

    // 开始校准
    ADC_StartCalibration(ADC1);
    while(ADC_GetCalibrationStatus(ADC1));

    // 允许ADC产生DMA请求
    ADC_DMACmd(ADC1, ENABLE);
}
