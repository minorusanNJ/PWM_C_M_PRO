//uart.c
#include "uart.h"
//USART2
#define CR1_UE		(1U << 13)
#define CR1_TE		(1U << 3)
#define	APB1_CLK	16000000UL
#define BAUDV		115200UL
#define	SR_TXE		(1U << 7)

void UART_init(void)
{
	USART2->BRR		=	(uint32_t)((APB1_CLK / BAUDV)+ 0.5);
	USART2->CR1		|=	(CR1_UE | CR1_TE);
}

void uart_tx_write(int ch)
{
	while(!(USART2->SR & SR_TXE)){}
	USART2->DR	=	(ch & 0xFF);
}
int __io_putchar(int ch)
{
	uart_tx_write(ch);
	return ch;
}
