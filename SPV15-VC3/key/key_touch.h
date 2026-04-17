/**
* @file  		key_touch.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2025-09-15 15:04
* @version     	V0.0
* @copyright    Copyright (c) 2017-2025  SpaceTouch Inc.
*/
#ifndef KEY_KEY_TOUCH_H_
#define KEY_KEY_TOUCH_H_

#include "key.h"

extern const key_interface_t key_touch_info;
int32_t touch_set_threshold(uint32_t *down_threshold,uint32_t* up_threshold);
int32_t touch_get_bl_data(uint32_t *data,int cnt);
int32_t touch_get_ev_data(uint32_t *data,int cnt);
int32_t touch_get_diff_data(uint32_t *data,int cnt);
void touch_key_wakeup(alarm_time_t period,uint32_t touch_cycle);

#endif /* KEY_KEY_TOUCH_H_ */
