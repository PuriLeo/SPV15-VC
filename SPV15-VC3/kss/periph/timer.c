/**
* @file  		timer.h
* @brief     	提供timer使用接口
* @details		初始化
* 				中断管理
* 				运行状态管理
* @author      	Aamu
* @date        	2023-05-31 16:51
* @version     	V0.0
* @copyright    Copyright (c) 2017-2023  SpaceTouch Inc.
*
* +v0.0
* 	timer api 建立
*/

#include "timer.h"

/**
* @brief      	TIMER通道时钟设置
* @details		none
* @param		chx			 ：DMA通道号 参数范围0-1
* 				source_clk	 ：source_clk可选时钟源，参数选timer_source_clk_t
* @return		none
* @note			选择时钟后，即使能时钟
*/
AS_DRIVER
void timer_clock_set(uint32_t chx,timer_source_clk_t source_clk)
{
	DEV_CMU->CLKEN0_f.TIMER = 1;
	DEV_RMU->RSTEN0_f.TIMER = 1;
	DEV_CMU->TIMERnCLK[chx] = source_clk|DEV_CMU_TIMERnCLK_EN_ENABLE;
}
/**
* @brief      	TIMER通道初始化
* @details		根据timer_init_parameter_t 参数初始化通道
* @param		chx			  ：TIMER通道号 参数范围0-1
* 				timer_init_param：dma_init_parameter_t结构体指针
* @return		none
* @note			调用该函数后，TIMER通道状态进入初始态TIMER_State_Inited
* @note			若信号来至GPIO，需要先配置GPIO
*/
AS_DRIVER
void timer_init(uint32_t chx,timer_init_parameter_t *timer_init_param)
{
	DEV_TIMER->TIMER[chx].CTL =  DEV_TIMER_CTL_DIRECTION_INCREASE
								|DEV_TIMER_CTL_CAP_START_EVENTSTART
								|timer_init_param->mode
								|timer_init_param->trigger_type
								|(timer_init_param->trigger_pin<<8)
								|timer_init_param->trigger_pin_debounce
								|DEV_TIMER_CTL_CAP_FMT_ENABLE
								|((timer_init_param->pridiv-1)<<20)
								;
	DEV_TIMER->TIMER[chx].LEN = timer_init_param->counter;

	if((timer_init_param->trigger_pin<29)
	&& (DEV_GPIO->CTL_f[timer_init_param->trigger_pin].OE!=Reset)
	&& (DEV_GPIO->CTL_f[timer_init_param->trigger_pin].IE==Reset)
	)
	{
		DEV_GPIO->CTL_f[timer_init_param->trigger_pin].LB = 1UL;
	}
}

/**
* @brief      	TIMER通道去初始化
* @details		none
* @param		chx			  ：TIMER通道号 参数范围0-1
* @return		none
* @note			调用该函数后，TIMER通道状态进入复位态TIMER_State_Reset
*/
AS_DRIVER
void timer_deinit(uint32_t chx)
{
	DEV_TIMER->IE &= ~(0x101UL<<chx);
	DEV_TIMER->PD = 0x101UL<<chx;

	DEV_TIMER->TIMER[chx].CTL=Reset;
	DEV_TIMER->TIMER[chx].LEN=Reset;
}

/**
* @brief      	获取TIMER通道状态
* @details		none
* @param		chx	：TIMER通道号 参数范围0-1
* @return		TIMER通道当前状态，值范围timer_state_t
* @note			TIMER_State_Inited时，可调用timer_start(),timer_deinit()，无效调用timer_init(),timer_abort(),timer_pause(),timer_resume(),timer_restart();
* 				TIMER_State_Reset时，可调用timer_init()，不可调用timer_start()，无效调用timer_deinit()，timer_abort(),timer_pause(),timer_resume(),timer_restart();
* 				TIMER_State_Running时，可调用timer_abort(),timer_pause(),timer_restart()，不可调用timer_init(),timer_deinit()函数，无效调用timer_start(),timer_resume();
* 				TIMER_State_Paused时，可调用timer_resume()，不可调用timer_init(),timer_deinit(),timer_abort()函数，无效调用timer_pause(),timer_start();
*/
timer_state_t timer_get_state(uint32_t chx)
{
	timer_state_t state = TIMER_State_Inited;
	if(DEV_TIMER->TIMER[chx].CTL_f.PAUSE != Reset)
	{
		state = TIMER_State_Paused;
	}
	else if(DEV_TIMER->TIMER[chx].CTL_f.RUN != Reset)
	{
		state = TIMER_State_Running;
	}
	else if((DEV_TIMER->TIMER[chx].CTL == Reset) ||
	(DEV_TIMER->TIMER[chx].LEN == Reset) )
	{
		state = TIMER_State_Reset;
	}
	else
	{
		state = TIMER_State_Inited;
	}

	return state;
}
