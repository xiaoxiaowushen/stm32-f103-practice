#ifndef __DMA_H
#define __DMA_H

#include "stm32f10x.h"

extern volatile u16 ADC_Buffer[10];

void DMA_Config(void);

#endif
