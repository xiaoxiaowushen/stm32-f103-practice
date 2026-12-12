#include "dma.h"

volatile u16 ADC_Buffer[10];

void DMA_Config(void)
{
    DMA_InitTypeDef d;

    // 开启DMA1时钟
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);

    // 配置外设地址和内存地址
    d.DMA_PeripheralBaseAddr = (u32)&ADC1->DR;
    d.DMA_MemoryBaseAddr = (u32)ADC_Buffer;

    // 搬运方向：外设到内存
    d.DMA_DIR = DMA_DIR_PeripheralSRC;

    // 搬运次数：10次
    d.DMA_BufferSize = 10;

    // 外设地址固定，内存地址自增
    d.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    d.DMA_MemoryInc = DMA_MemoryInc_Enable;

    // 外设和内存的数据宽度均为16位
    d.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
    d.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;

    // 循环搬运模式
    d.DMA_Mode = DMA_Mode_Circular;

    // 中等优先级
    d.DMA_Priority = DMA_Priority_Medium;

    // 禁止内存到内存模式
    d.DMA_M2M = DMA_M2M_Disable;

    // 初始化DMA1通道1
    DMA_Init(DMA1_Channel1, &d);

    // 使能DMA1通道1
    DMA_Cmd(DMA1_Channel1, ENABLE);
}
