#ifndef __WWDG_H
#define __WWDG_H
#include "stm32f10x.h"

typedef unsigned char u8;
typedef unsigned int u32;

void WWDG_Init(u8 tr, u8 wr, u32 fprer);
void WWDG_Set_Counter(u8 cnt);
void WWDG_NVIC_Init(void);
void WWDG_IRQHandler(void);

#endif

