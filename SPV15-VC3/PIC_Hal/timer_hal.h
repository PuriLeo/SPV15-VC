/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-03-07 00:11:32
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-21 20:35:43
 */
#ifndef __TIMER_HAL_H__
#define __TIMER_HAL_H__



void Usertimer_Init(void);

int User_Timer_Init(uint8_t timer_id, uint32_t us);

int User_Timer_Reset(uint8_t timer_id);







#endif

