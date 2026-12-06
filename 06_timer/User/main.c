#include "stm32f10x.h"
#include "led.h"
#include "timer.h"

int main(void)
{
	LED_Init();
	TIM2_Init();
  while(1)
  {

  }
}
