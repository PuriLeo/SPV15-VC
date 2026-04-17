/*
 * lvd.h
 *
 *  Created on: Jun 26, 2023
 *      Author: QzThrone
 */

#ifndef PERIPH_LVD_H_
#define PERIPH_LVD_H_

typedef enum {

	LVD_Volt_2v0 = 0ul,
	LVD_Volt_2v2 = 1ul,
	LVD_Volt_2v4 = 2ul,
	LVD_Volt_2v6 = 3ul,
	LVD_Volt_2v8 = 4ul,
	LVD_Volt_3v0 = 5ul,
	LVD_Volt_3v2 = 6ul,
	LVD_Volt_3v4 = 7ul
} lvd_volt_t;

typedef enum {
	LVD_Event_High_Level	= 0ul,
	LVD_Event_Low_Level		= 1ul,
	LVD_Event_Rising_Edge	= 2ul,
	LVD_Event_Falling_Edge	= 3ul
} lvd_event_t;

typedef enum {
	LVD_Debounce_Time_0us	= 0ul,
	LVD_Debounce_Time_31us	= 1ul,	
	LVD_Debounce_Time_93us	= 2ul,
	LVD_Debounce_Time_218us	= 3ul,	
	LVD_Debounce_Time_468us	= 4ul,
	LVD_Debounce_Time_968us	= 5ul,	
	LVD_Debounce_Time_1968us= 6ul,
	LVD_Debounce_Time_3968us= 7ul	
} lvd_debounce_time_t;

void lvd_init(lvd_volt_t volt, lvd_event_t event, lvd_debounce_time_t debounce);

/**
 * @brief lvd单元去初始化。
 * @return 无
 */
__STATIC_FORCEINLINE void lvd_deinit(void)
{
	DEV_PMU->LVD_CTL = 0x20;
}

#endif /* PERIPH_LVD_H_ */
