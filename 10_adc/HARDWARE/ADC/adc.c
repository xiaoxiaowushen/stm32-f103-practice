 #include "adc.h"
 #include "delay.h"
 
 void My_Adc_Init()
 {
	 ADC_InitTypeDef a;
	 GPIO_InitTypeDef d;
	 
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_ADC1,ENABLE);
	 
	 //PA1模拟通道输入引脚
	 d.GPIO_Pin = GPIO_Pin_1;
	 d.GPIO_Mode = GPIO_Mode_AIN;
	 GPIO_Init(GPIOA,&d);
	 
	 ADC_DeInit(ADC1);
	 
	 a.ADC_Mode = ADC_Mode_Independent;
	 a.ADC_ScanConvMode = DISABLE;//模数转换工作在单通道模式
	 a.ADC_ContinuousConvMode = DISABLE;//模数转换工作在单词转换模式
	 a.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;//软件转换
	 a.ADC_DataAlign = ADC_DataAlign_Right;//数据右对齐
	 a.ADC_NbrOfChannel = 1;//顺序进行规则转换的ADC通道的数目
	 ADC_Init(ADC1,&a);
	 
	 ADC_Cmd(ADC1,ENABLE);
	 
	 ADC_ResetCalibration(ADC1);
	 
	 while(ADC_GetResetCalibrationStatus(ADC1));//复位校准是否完成
	 
	 ADC_StartCalibration(ADC1);
	 
	 while(ADC_GetCalibrationStatus(ADC1));//正式校准是否完成
	 
	 //	ADC_SoftwareStartConvCmd(ADC1, ENABLE);
 }
 
 u16 Get_Adc(u8 ch)
 {
	 ADC_RegularChannelConfig(ADC1,ch,1,ADC_SampleTime_239Cycles5);
	 
	 ADC_SoftwareStartConvCmd(ADC1,ENABLE);
	 
	 while(!ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC));
	 
	 return ADC_GetConversionValue(ADC1);
 }
 
 u16 Get_Adc_Average(u8 ch,u8 times)
 {
	 u32 temp_val = 0;
	 u8 t;
	 for(t=0;t<times;t++)
	 {
		 temp_val +=Get_Adc(ch);
		 delay_ms(5);
	 }
	 return temp_val/times;
 }
 