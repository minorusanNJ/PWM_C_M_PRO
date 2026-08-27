//tim3.c
#include "tim3.h"

/*
 * STM32F411
 *
 * TIM3_CH1 = PA6
 *
 * TIM3 clock = 16 MHz
 * PSC = 15
 *
 * 16 MHz / (15 + 1)
 * = 1 MHz
 *
 * 1 count = 1 us
 */

#define CR1_CEN            (1U << 0)

#define DIER_CC1IE         (1U << 1)

/* CCMR1 */
#define CCMR1_CC1S_RST     ~(3U << 0)
#define CCMR1_CC1S_TI1     (1U << 0)

/* CCER */
#define CCER_CC1E          (1U << 0)
#define CCER_CC1P          (1U << 1)
#define CCER_CC1NP         (1U << 3)

/* TIM3 */
#define PSC_V              15
#define ARR_V              0xFFFF

void TIM3_inp_cap_init(void)
{
    /*
     * Stop TIM3
     */
    TIM3->CR1 = 0;

    /*
     * Timer period
     */
    TIM3->PSC = PSC_V;
    TIM3->ARR = ARR_V;

    /*
     * CH1 = Input Capture
     * CC1S = 01
     * TI1 is connected to IC1
     */
    TIM3->CCMR1 &= CCMR1_CC1S_RST;
    TIM3->CCMR1 |= CCMR1_CC1S_TI1;

    /*
     * Clear CC1 configuration
     */
    TIM3->CCER = 0;

    /*
     * BOTH EDGE CAPTURE
     *
     * CC1E  = 1
     * CC1P  = 1
     * CC1NP = 1
     */
    TIM3->CCER |=
          CCER_CC1E
        | CCER_CC1P
        | CCER_CC1NP;

    /*
     * Enable CC1 interrupt
     */
    TIM3->DIER = 0;
    TIM3->DIER |= DIER_CC1IE;

    /*
     * Clear pending flags
     */
    TIM3->SR = 0;

    /*
     * Enable TIM3 interrupt
     */
    NVIC_EnableIRQ(TIM3_IRQn);

    /*
     * Start TIM3
     */
    TIM3->CR1 |= CR1_CEN;
}
