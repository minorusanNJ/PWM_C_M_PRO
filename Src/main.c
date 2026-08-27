//main.c
#include "system.h"
#include "bsp.h"
#include "tim3.h"
#include <stdio.h>

volatile uint16_t capture_value = 0;

volatile uint16_t rising_capture = 0;
volatile uint16_t falling_capture = 0;

volatile uint16_t high_time = 0;
volatile uint16_t period = 0;

volatile uint8_t edge_state = 0;
volatile uint8_t capture_ready = 0;


/*
 * edge_state
 *
 * 0 = 次はRising
 * 1 = 次はFalling
 *
 * 最初はRisingから開始
 */


/* =========================================================
 * TIM3 Interrupt
 * ========================================================= */

void TIM3_IRQHandler(void)
{
    if (TIM3->SR & TIM3_CC1IF)
    {
        /*
         * CCR1を最初に読む
         */
        capture_value = (uint16_t)TIM3->CCR1;

        /*
         * Rising
         */
        if (edge_state == 0)
        {
            rising_capture = capture_value;

            edge_state = 1;
        }

        /*
         * Falling
         */
        else
        {
            falling_capture = capture_value;

            /*
             * High time
             */
            if (falling_capture >= rising_capture)
            {
                high_time =
                    falling_capture - rising_capture;
            }
            else
            {
                /*
                 * TIM3 overflow
                 */
                high_time =
                    (uint16_t)(
                        0x10000U
                        - rising_capture
                        + falling_capture
                    );
            }

            capture_ready = 1;

            edge_state = 0;
        }

        /*
         * Clear CC1IF
         */
        TIM3->SR &= ~TIM3_CC1IF;
    }
}


/* =========================================================
 * main
 * ========================================================= */

int main(void)
{
    system_16m_init();

    bsp_init();

    while (1)
    {
        if (capture_ready)
        {
            uint16_t rising;
            uint16_t falling;
            uint16_t high;

            /*
             * ISRとの競合を避けるため
             * 一度ローカル変数へコピー
             */
            __disable_irq();

            rising  = rising_capture;
            falling = falling_capture;
            high    = high_time;

            capture_ready = 0;

            __enable_irq();

            printf("Rising  = %u us\r\n", rising);
            printf("Falling = %u us\r\n", falling);
            printf("High    = %u us\r\n", high);
            printf("\r\n");
        }
    }
}
