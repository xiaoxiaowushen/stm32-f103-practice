#include "stm32f10x.h"
#include "led.h"
#include "delay.h"
#include "exti.h"
#include "key.h"

int main(void)
{
    uint8_t key;

    LED_Init();
    KEY_Init();
    delay_init();
    MY_EXTI_Init();

    while (1)
    {
        if (key_flag != 0)
        {
            key = key_flag;
            key_flag = 0;
            delay_ms(20);

            switch (key)
            {
                case 1:
                    if (GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_13) == Bit_RESET)
                    {
                        LED1_Toggle();
                        while (GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_13) == Bit_RESET) { }
                    }
                    break;

                case 2:
                    if (GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_14) == Bit_RESET)
                    {
                        LED2_Toggle();
                        while (GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_14) == Bit_RESET) { }
                    }
                    break;

                case 3:
                    if (GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_15) == Bit_RESET)
                    {
                        LED3_Toggle();
                        while (GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_15) == Bit_RESET) { }
                    }
                    break;

                default:
                    break;
            }

            delay_ms(20);
            key_flag = 0;
        }
    }
}
