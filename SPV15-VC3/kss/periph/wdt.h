/*
 * wdt.h
 *
 *  Created on: Jul 21, 2023
 *      Author: QzThrone
 */

#ifndef PERIPH_WDT_H_
#define PERIPH_WDT_H_

#include "platform.h"

typedef enum
{
	WDT_10ms = 0ul,
	WDT_125ms = 1ul,
	WDT_250ms = 2ul,
	WDT_500ms = 3ul,
	WDT_1s = 4ul,
	WDT_2s = 5ul,
	WDT_4s = 6ul,
	WDT_8s = 7ul
} wdog_time_t;

__STATIC_FORCEINLINE void wdt_start(wdog_time_t wdog_time)
{
	DEV_RMU->WDOG =
		(wdog_time << 4)	|
		DEV_RMU_WDOG_RESET_EN	|
		DEV_RMU_WDOG_WDOG_CLR	|
		DEV_RMU_WDOG_WDOG_EN_ENABLE;
}

__STATIC_FORCEINLINE void wdt_stop(void)
{
	DEV_RMU->WDOG = 0;
}

__STATIC_FORCEINLINE void wdt_clear(void)
{
	DEV_RMU->WDOG_f.WDOG_CLR = 1;
}

#endif /* PERIPH_WDT_H_ */
