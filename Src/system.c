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
