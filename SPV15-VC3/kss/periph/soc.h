/*
 * soc.h
 *
 *  Created on: Jul 21, 2023
 *      Author: QzThrone
 */

#ifndef PERIPH_SOC_H_
#define PERIPH_SOC_H_

#include "platform.h"

typedef enum
{
	BROM_Flag_FW_Update_Requst = 0ul,
	BROM_Flag_Fast_Reboot = 1ul,
	BROM_Flag_Flash_3Wire = 2ul,
	BROM_Flag_Update_Timeout_Speed_Up = 3ul
} brom_flag_t;

/**
 * @brief 使能brom预设功能标志位。
 * @return 无
 */
__STATIC_FORCEINLINE void soc_set_brom_flag(brom_flag_t bit)
{
	if (__builtin_constant_p(bit))
	{
		__asm__ volatile("bseti %0, %1, %2"
						: "=r"(DEV_GLOBAL->PRIVATE)
						: "r"(DEV_GLOBAL->PRIVATE), "i"(31 & bit)
					 	);
	}
	else
	{
		__asm__ volatile("bset %0, %1, %2"
						: "=r"(DEV_GLOBAL->PRIVATE)
						: "r"(DEV_GLOBAL->PRIVATE), "r"(bit)
						);
	}
}

void soc_reboot(void);

#endif /* PERIPH_SOC_H_ */
