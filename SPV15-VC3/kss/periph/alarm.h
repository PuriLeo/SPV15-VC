/*
 * alarm.h
 *
 *  Created on: Jun 14, 2023
 *      Author: QzThrone
 */

#ifndef PERIPH_ALARM_H_
#define PERIPH_ALARM_H_

#include "platform.h"

typedef enum
{
  Alarm_As_Active_Mode_PMU_Timer = 0ul,
  Alarm_As_Low_Power_Mode_Wakeup_Source = 1ul
} alarm_role_t;

typedef enum
{
  Alarm_Timer_10ms	= 0ul,
  Alarm_Timer_25ms	= 1ul,
  Alarm_Timer_50ms	= 2ul,
  Alarm_Timer_100ms	= 3ul,
  Alarm_Timer_250ms	= 4ul,
  Alarm_Timer_500ms	= 5ul,
  Alarm_Timer_1s	= 6ul,
  Alarm_Timer_2s	= 7ul
} alarm_time_t;


/**
 * @brief alarm单元配置初始化。
 * @param role:		alarm工作场景设置，通过枚举定义alarm_role_t选择。
 * @param period:	alarm定时周期设置，通过枚举定义alarm_time_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void alarm_init(alarm_role_t role, alarm_time_t period)
{
	DEV_PMU->ALARM_CTL = (role<<10)|(period<<4)|1ul;
}

/**
 * @brief alarm单元去初始化。
 * @return 无
 */
__STATIC_FORCEINLINE void alarm_deinit(void)
{
	DEV_PMU->ALARM_CTL = 0x2;
}

/**
 * @brief alarm单元手动开启计时。
 * @return 无
 */
__STATIC_FORCEINLINE void alarm_manually_start()
{
	DEV_PMU->ALARM_CTL_f.ALARM_ON = 1;
}

/**
 * @brief alarm单元手动关闭计时，alarm内部计数清0。
 * @return 无
 */
__STATIC_FORCEINLINE void alarm_manually_stop()
{
	DEV_PMU->ALARM_CTL_f.ALARM_ON = 0;
}

#endif /* PERIPH_ALARM_H_ */
