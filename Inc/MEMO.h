//main.c
#include "system.h"
#include "bsp.h"
#include "tim3.h"
#include <stdio.h>

volatile uint16_t mill_sec = 0;

int main(void)
{
	system_16m_init();
	bsp_init();

	while(1)
	{

	}

}

void SysTick_Handler(void)
{
	mill_sec++;
	if(mill_sec >= 1000)
	{
		mill_sec = 0;
		GPIOA->ODR	^=	(1U << 5);
	}
}

void tim3_call_back(void)
{
	uint16_t rising_cap, falling_cap, high_time, low_time;
//	printf("CC1NP & CC1P %d\r\n", (TIM3->CCER & (FALLING_EDGE_CHK | RISING_EDGE_CHK)));

	if ((TIM3->CCER & (FALLING_EDGE_CHK | RISING_EDGE_CHK)) == 0)
	{
		TIM3->CCER	|=	(1U << 1);
		rising_cap = (uint16_t)TIM3->CCR1;
		printf("Rising capture %d \r\n", rising_cap);
	}
	else if ((TIM3->CCER & (FALLING_EDGE_CHK | RISING_EDGE_CHK)) == FALLING_EDGE_CHK)
	{
		TIM3->CCER	&=	~(1U << 1);
		falling_cap = (uint16_t)TIM3->CCR1;
		printf("Falling capture %d \r\n", falling_cap);
	}//Both edge の場合、 == (FALLING_EDGE_CHK | RISING_EDGE_CHK)

	if(falling_cap >= rising_cap)
	{
		high_time = falling_cap - rising_cap;
		printf("High time %d \r\n", high_time);
	}
	else
	{
		low_time = rising_cap - falling_cap;
		printf("Low time %d \r\n", low_time);
	}

}

void TIM3_IRQHandler(void)
{


	if(TIM3->SR & SR_CC1IF)
	{
		TIM3->SR	&=	~SR_CC1IF;
		tim3_call_back();
	}
}
//bsp.h
#ifndef __BSP_H__
#define __BSP_H__

#include "stm32f4xx.h"

void bsp_init(void);

#endif
//bsp.c
#include "bsp.h"
#include "systick.h"
#include "gpio.h"
#include "tim2.h"
#include "tim3.h"
#include "uart.h"



void bsp_init(void)
{
	//systick_1ms_counter();  //クロック周波数確認だけ
	GPIO_init();
	UART_init();
	TIM2_PWM_init();		//Generate PWM pulse
	TIM3_inp_cap_init();	//Input Capture PWM
}
//gpio.h
#ifndef __GPIO_H__
#define __GPIO_H__

#include "stm32f4xx.h"

void GPIO_init(void);

#endif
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
//system.h
#ifndef __SYS_H__
#define __SYS_H__

#include "stm32f4xx.h"

void system_16m_init(void);

#endif
//system.c
#include "system.h"

#define SW_STARTUP_TIMEOUT	((uint16_t)0x100)

//Flash
#define	ACR_LATENCY_RST		~(0xF << 0)//16MHz : 0
//RCC
#define	CR_HSI0N			(1U << 0)
#define CR_HSIRDY			(1U << 1)
#define CFGR_PPRE2_RST		~(7U << 13)//分周無し
#define CFGR_PPRE1_RST		~(7U << 10)//分周無し
#define CFGR_HPRE_RST		~(0xF << 4)//分周無し
#define CFGR_SW_HSI			~(3U << 0)
#define CFGR_SWS_HSI		~(3U << 2)
#define CFGR_SWS			(3U << 2)  //&の確認の為
void system_16m_init(void)
{
	uint32_t	counter = 0;

	FLASH->ACR		&=	ACR_LATENCY_RST;
	RCC->CR			|=	CR_HSI0N;
	while(!(RCC->CR & CR_HSIRDY)){}
	RCC->CFGR		&=	(	CFGR_PPRE2_RST
						&	CFGR_PPRE1_RST
						&	CFGR_HPRE_RST
						&	CFGR_SW_HSI		);
	while((RCC->CFGR & CFGR_SWS) != 0)	// 00&11 == 0, 01&11 OR 10&11 OR 11&11 !=0
	{
		counter++;
		if (counter > SW_STARTUP_TIMEOUT) {
			//Error_Handler();
		}
	}

}
//systick.h
#ifndef __SYSTICK_H__
#define __SYSTICK_H__

#include "stm32f4xx.h"

//void systick_1ms_counter(void);　//クロック周波数確認だけ

#endif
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
//tim2.h
#ifndef __TIM2_H__
#define __TIM2_H__

#include "stm32f4xx.h"

void TIM2_PWM_init(void);

#endif
//tim2.c
#include "tim2.h"
//RCC Activated on gpio
//TIM2
#define	CR1_CEN			(1U << 0)
#define PSC_V			15999 	//1μs　1M数えて1秒	15
#define ARR_V			199//2000μs 2ms			1999
#define CCR_V			100	//Duty 25%			500
/*
 * Duty % = (CCR_V / ARR +1) x 100
 */
#define CCMR1_CC1S_0	~(3U << 0)	//00 as output
#define CCMR1_OC1M_PWM	(6U << 4)	//PWM mode
#define CCMR1_OC1PE_EN	(1U << 3)	//Preload enable
#define CCER_CC1E		(1U << 0)	//CH1 enable
#define CR1_ARPE		(1U << 7)	//Auto-reload preload enable
#define EGR_UG			(1U << 0)	//Update generation
//SR = 0;
void TIM2_PWM_init(void)
{
	TIM2->CR1	=	0;		//Stop timer
	TIM2->ARR	=	ARR_V;
	TIM2->PSC	=	PSC_V;
	TIM2->CCR1	=	CCR_V;
	TIM2->CCMR1	&=	CCMR1_CC1S_0;
	TIM2->CCMR1	|=	(CCMR1_OC1M_PWM | CCMR1_OC1PE_EN);
	TIM2->CCER	|=	CCER_CC1E;
	TIM2->EGR	|=	EGR_UG;
	TIM2->SR	=	0;
	TIM2->CR1	|=	(CR1_ARPE | CR1_CEN);
}
//tim3.h
#ifndef __TIM3_H__
#define __TIM3_H__

#include "stm32f4xx.h"

#define SR_CC1IF			(1U << 1)
#define RISING_EDGE_CHK		(1U << 3)
#define FALLING_EDGE_CHK	(1U << 1)

void TIM3_inp_cap_init(void);

#endif
//tim3.c
#include "tim3.h"
//TIM3
#define	CR1_CEN			(1U << 0)
#define	DIER_CC1IE		(1U << 1)	//ch1 interrupt enable
#define CCMR1_CC1S_RST	~(3U << 0)	//Reset
#define CCMR1_CC1S_1	(1U << 0)	//ch1 pin1
#define CCER_CC1_EN		(1U << 0)	//Capture enable
#define PSC_V			15
#define ARR_V			0xFFFF
#define CCER_CC1P_0		~(1U << 1)	//Rising edge
#define CCER_CC1NP_0	~(1U << 3)	//Ditto
//#define CCER_CC1P_2		(1U << 1)	//Both edge
//#define CCER_CC1NP_2	(1U << 3)	//Ditto
#define DIER_UIE_0		~(1U << 0)	//Update interrupt is not need
//#define SR_CC1IF はtim3.hに作成

void TIM3_inp_cap_init(void)
{
	TIM3->CR1		=	0;
	TIM3->ARR		=	ARR_V;
	TIM3->PSC		=	PSC_V;
	TIM3->CCMR1		&=	CCMR1_CC1S_RST;
	TIM3->CCER		&=	(CCER_CC1P_0 & CCER_CC1NP_0);
	TIM3->DIER		&=	DIER_UIE_0;
	TIM3->DIER		|=	DIER_CC1IE;
	TIM3->CCMR1		|=	CCMR1_CC1S_1;
	TIM3->CCER		|=	(/*CCER_CC1P_2 | CCER_CC1NP_2 |*/ CCER_CC1_EN);
	NVIC_EnableIRQ(TIM3_IRQn);
	TIM3->CR1		|=	CR1_CEN;
}
//uart.h
#ifndef __UART_H__
#define __UART_H__

#include "stm32f4xx.h"

void UART_init(void);

#endif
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
