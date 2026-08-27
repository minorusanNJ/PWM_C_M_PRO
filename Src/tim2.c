//tim2.c
#include "tim2.h"
//RCC Activated on gpio
//TIM2
#define	CR1_CEN			(1U << 0)
#define PSC_V			15 	//1μs　1M数えて1秒	15		15999
#define ARR_V			1999//2000μs 2ms			1999	199
#define CCR_V			500	//Duty 25%			500		100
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
