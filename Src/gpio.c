//gpio.c
#include "gpio.h"
/*
 * TIM2 ch1 pa5 AF01, TIM3 CH1 PA6 AF02, BOTH APB1NER
 * USART2 apb1, pa2 af07
 */
//RCC apb1enr
#define 	TIM2EN		(1U << 0)
#define 	TIM3EN		(1U << 1)
#define		GPIOAEN		(1U << 0)
#define		USART2EN	(1U << 17)
//GPIOA
#define		MODER5_RST	~(3U << (5 * 2))
#define		MODER6_RST	~(3U << (6 * 2))
#define 	MODER5_AF	(2U << (5 * 2))
#define 	MODER6_AF	(2U << (6 * 2))
#define 	AFRL5_RST	~(0xF << (5 * 4))
#define 	AFRL6_RST	~(0xF << (6 * 4))
#define		AFRL5_AF01	(1U << (5 * 4))
#define		AFRL6_AF02	(2U << (6 * 4))
#define		MODER2_RST  ~(3U << (2 * 2))
#define 	MODER2_AF	(2U << (2 * 2))
#define		AFRL2_RST	~(0xF << (2 * 4))
#define 	AFRL2_AF07	(7U << (2 * 4))

void GPIO_init(void)
{
	RCC->APB1ENR	|=	(TIM2EN | TIM3EN | USART2EN);
	RCC->AHB1ENR	|=	GPIOAEN;
	GPIOA->MODER	&=	(MODER5_RST & MODER6_RST & MODER2_RST);
	GPIOA->MODER	|=	(MODER5_AF | MODER6_AF | MODER2_AF);
	GPIOA->AFR[0]	&=	(AFRL5_RST & AFRL6_RST & AFRL2_RST);
	GPIOA->AFR[0]	|=	(AFRL5_AF01 | AFRL6_AF02 | AFRL2_AF07);
}
