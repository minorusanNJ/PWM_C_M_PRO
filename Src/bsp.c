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
