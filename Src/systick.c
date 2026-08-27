//systick.c
#include "systick.h"
/*
 * クロックが正しいかLEDで確認するために、システィックで1msのカウンターを作り
 * 1000ms毎にLEDをトグルする。確認後は、bspから//で省く。
 */
//RCC AHB1 & gpioa5
#define GPIOAEN				(1U << 0)
#define GPIOA5_MODER_RST	~(3U << (5 * 2))
#define	GPIOA5_MODER_OUT	(1U << (5 * 2))
//SysTick
#define	SYSCLK				16000000U
#define CLKSOURCE			(1U << 2)
#define	TICKINT				(1U << 1)
#define ENABLE				(1U << 0)

void systick_1ms_counter(void)
{
	RCC->AHB1ENR	|=	GPIOAEN;
	GPIOA->MODER	&=	GPIOA5_MODER_RST;
	GPIOA->MODER	|=	GPIOA5_MODER_OUT;
	SysTick->LOAD	=	(SYSCLK * 0.001) - 1;
	SysTick->VAL	=	0;
	SysTick->CTRL	|=	(	CLKSOURCE
						|	TICKINT
						|	ENABLE		);
	NVIC_EnableIRQ(SysTick_IRQn);
}
