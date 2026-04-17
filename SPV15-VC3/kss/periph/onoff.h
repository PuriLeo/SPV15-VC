/*
 * onoff.h
 *
 *  Created on: Jun 20, 2023
 *      Author: QzThrone
 */

#ifndef PERIPH_ONOFF_H_
#define PERIPH_ONOFF_H_

#include "gpio.h"
#include "pmu.h"

typedef enum
{
	ONOFF_Pull_None = 0ul,
	ONOFF_Pull_Up_300K	= 1ul,
	ONOFF_Pull_Up_10K	= 2ul,
	ONOFF_Pull_Down_100K	= 3ul,
	ONOFF_Pull_Down_10K	= 4ul
} onoff_pin_pull_t;

typedef enum
{
	ONOFF_Event_Edge_Fall	= 0ul,
	ONOFF_Event_Edge_Rise	= 1ul,
	ONOFF_Event_Edge_Low	= 2ul,
	ONOFF_Event_Edge_High	= 3ul,
} onoff_event_edge_t;

typedef enum
{
	ONOFF_OP_And = 0ul,
	ONOFF_OP_Or = 1ul
} onoff_mutil_pin_op_t;

typedef enum
{
	ONOFF_Debounce_Time_32us	= 0ul,
	ONOFF_Debounce_Time_64us	= 1ul,
	ONOFF_Debounce_Time_128us	= 2ul,
	ONOFF_Debounce_Time_256us	= 3ul,
	ONOFF_Debounce_Time_512us	= 4ul,
	ONOFF_Debounce_Time_1024us	= 5ul,
	ONOFF_Debounce_Time_2048us	= 6ul,
	ONOFF_Debounce_Time_4096us	= 7ul
} onoff_debounce_time_t;

struct onoff_wakeup_pin
{
	u8 pull_select : 3;	//ref:onoff_pin_pull_t
	u8 pin_select : 5;	//ref:
};

struct onoff_wakeup_group
{
	uint32_t bmp_pin_sel : 24;
	uint32_t debounce_time : 3;	//ref:onoff_debounce_time_t
	uint32_t mutil_pin_op : 1;	//ref:onoff_mutil_pin_op_t
	uint32_t event_edge : 2;	//ref:onoff_event_edge_t
};

struct onoff_wakeup_param
{
	struct onoff_wakeup_pin *pins;
	u32 pin_count;
	struct onoff_wakeup_group wakeup_group[4];
};

void onoff_init(struct onoff_wakeup_param *param);
void onoff_deinit(void);

#endif /* PERIPH_ONOFF_H_ */
