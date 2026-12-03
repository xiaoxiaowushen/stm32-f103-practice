#include "usart.h"
#include "stm32f10x.h"
#include <stdio.h>          

int fputc(int ch, FILE *f)
{
    USART_SendData(USART1, (u8)ch);                    /* 把字符塞进发送寄存器 */
    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);  /* 等这一个字符发完 */
    return ch;                                          /* 库规定要返回这个字符 */
}

void uart_init(u32 baudrate)
{
	GPIO_InitTypeDef g;
	USART_InitTypeDef u;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);

	g.GPIO_Pin = GPIO_Pin_9;
	g.GPIO_Speed = GPIO_Speed_50MHz;
	g.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA,&g);
		
	g.GPIO_Pin = GPIO_Pin_10;
	g.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA,&g);
	
	u.USART_BaudRate = baudrate;
	u.USART_WordLength = USART_WordLength_8b;
	u.USART_StopBits = USART_StopBits_1;
	u.USART_Parity = USART_Parity_No;
	u.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	u.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	
	USART_Init(USART1,&u);
	//USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);
	USART_Cmd(USART1,ENABLE);
}

