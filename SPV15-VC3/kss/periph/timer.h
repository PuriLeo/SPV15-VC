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
#ifndef __PERIPH_TIMER_H__
#define __PERIPH_TIMER_H__

#include "platform.h"

typedef enum
{
	TIMER_Clock_SYSCLK = DEV_CMU_TIMERnCLK_SEL_SYS_CLK,
	TIMER_Clock_OSCPMU = DEV_CMU_TIMERnCLK_SEL_OSC_PMU,
	TIMER_Clock_OSCAUDIO = DEV_CMU_TIMERnCLK_SEL_OSC_AUDIO,
	TIMER_Clock_OSCCORE = DEV_CMU_TIMERnCLK_SEL_OSC_CORE,
	TIMER_Clock_EXTCLK = DEV_CMU_TIMERnCLK_SEL_EXT_CLK
}timer_source_clk_t;

typedef enum
{
	TIMER_Timer_Single_Mode = DEV_TIMER_CTL_MODE_TIMER,
	TIMER_Timer_Circular_Mode = DEV_TIMER_CTL_MODE_TIMER|DEV_TIMER_CTL_RELOAD_EN_RELOADMODE,
	TIMER_Counter_Single_Mode = DEV_TIMER_CTL_MODE_COUNTER,
	TIMER_Counter_Circular_Mode = DEV_TIMER_CTL_MODE_COUNTER|DEV_TIMER_CTL_RELOAD_EN_RELOADMODE,
	TIMER_Capture_Single_Mode = DEV_TIMER_CTL_MODE_CAPTURE|DEV_TIMER_CTL_CAP_SINGLE_SINGLE,
	TIMER_Capture_Circular_Mode = DEV_TIMER_CTL_MODE_CAPTURE|DEV_TIMER_CTL_RELOAD_EN_RELOADMODE
}timer_mode_t;

typedef enum
{
	/*计数模式和捕获模式时选择*/
	TIMER_Rise_Edge = DEV_TIMER_CTL_EDGE_FREERUN,								//上升沿
	TIMER_Fall_Edge = DEV_TIMER_CTL_EDGE_HIGHLEVEL,								//下降沿
	TIMER_Both_Edge = DEV_TIMER_CTL_EDGE_LOWLEVEL,								//双边沿
	TIMER_Rise_Fall = DEV_TIMER_CTL_EDGE_PAUSE|DEV_TIMER_CTL_CAP_POL_RISE_FALL,	//双边沿之 上升沿到下降沿，只有捕获模式有效
	TIMER_Fall_Rise = DEV_TIMER_CTL_EDGE_PAUSE|DEV_TIMER_CTL_CAP_POL_FALL_RISE,	//双边沿之 下降沿到上升沿，只有捕获模式有效
	/*计时器式时选择*/
	TIMER_Free_Run = DEV_TIMER_CTL_EDGE_FREERUN,								//不受触发信号影响，计时
	TIMER_High_Level=DEV_TIMER_CTL_EDGE_HIGHLEVEL,								//触发信号高时计时
	TIMER_Low_Level =DEV_TIMER_CTL_EDGE_LOWLEVEL,								//触发信号低时计时
}timer_trigger_t;

typedef enum
{
	TIMER_Debounce_0CYCLE = DEV_TIMER_CTL_DEBOUNCE_0CYCLE,
	TIMER_Debounce_2CYCLE = DEV_TIMER_CTL_DEBOUNCE_2CYCLE,
	TIMER_Debounce_4CYCLE = DEV_TIMER_CTL_DEBOUNCE_4CYCLE,
	TIMER_Debounce_8CYCLE = DEV_TIMER_CTL_DEBOUNCE_8CYCLE,
	TIMER_Debounce_16CYCLE = DEV_TIMER_CTL_DEBOUNCE_16CYCLE,
	TIMER_Debounce_32CYCLE = DEV_TIMER_CTL_DEBOUNCE_32CYCLE,
	TIMER_Debounce_64CYCLE = DEV_TIMER_CTL_DEBOUNCE_64CYCLE,
	TIMER_Debounce_128CYCLE = DEV_TIMER_CTL_DEBOUNCE_128CYCLE,
}timer_debounce_t;

typedef enum
{
	TIMER_Counter_IT=0UL,
	TIMER_Overflow_IT = 0UL,
	TIMER_Capture_IT=8UL
}timer_it_type_t;

typedef enum
{
	TIMER_Capture_Start_Software = 0UL,	//调用timer_start()捕获计数开始
	TIMER_Capture_Start_Event = 1UL		//调用timer_start()后，第一个触发事件后捕获计数开始
}timer_capture_start_t;


typedef struct
{
	uint32_t mode;					//TIMER工作模式，参数timer_mode_t
	uint32_t trigger_pin;			//触发信号输入脚，范围0-31，其中29 timer0_run,30 timer1_run,31 dbio_o[0]
	uint32_t trigger_pin_debounce;	//触发信号输入脚debounce时间，参数timer_debounce_t
	uint32_t trigger_type;			//触发信号方式，参数timer_trigger_t
	uint32_t pridiv;				//触发信号分频，参数1-32
	uint32_t counter;				//计数溢出值1-0xffff
	//uint32_t dir;					//计数方向
	//uint32_t cap_polarity;		//捕获值最高位是否表极性
}timer_init_parameter_t;


typedef enum
{
	TIMER_State_Inited = 0UL,		//初始状态，timer_init() 或 timer_abort()函数进入该状态
	TIMER_State_Reset = 1UL,		//复位状态，timer_deinit()函数进入该状态
	TIMER_State_Running = 2UL,		//运行状态，timer_start()、timer_restart() 或 timer_resume()函数进入该状态
	TIMER_State_Paused = 3UL,		//暂停状态，dma_pause()函数进入该状态
}timer_state_t;

/**
* @brief      	TIMER通道时钟设置
* @details		none
* @param		chx			 ：DMA通道号 参数范围0-1
* 				source_clk	 ：source_clk可选时钟源，参数选timer_source_clk_t
* @return		none
* @note			none
*/
AS_DRIVER
void timer_clock_set(uint32_t chx,timer_source_clk_t source_clk);

/**
* @brief      	TIMER通道初始化
* @details		根据timer_init_parameter_t 参数初始化通道
* @param		chx			  ：TIMER通道号 参数范围0-1
* 				timer_init_param：dma_init_parameter_t结构体指针
* @return		none
* @note			调用该函数后，TIMER通道状态进入初始态TIMER_State_Inited
*/
AS_DRIVER
void timer_init(uint32_t chx,timer_init_parameter_t *timer_init_param);

/**
* @brief      	TIMER通道去初始化
* @details		none
* @param		chx			  ：TIMER通道号 参数范围0-1
* @return		none
* @note			调用该函数后，TIMER通道状态进入复位态TIMER_State_Reset
*/
AS_DRIVER
void timer_deinit(uint32_t chx);

/**
* @brief      	TIMER通道开始运行
* @details		none
* @param		chx			  ：TIMER通道号 参数范围0-1
* @return		none
* @note			调用该函数后，TIMER通道状态进入运行态TIMER_State_Running
*/
__STATIC_FORCEINLINE void timer_start(uint32_t chx)
{
	__asm__ volatile("bseti %0,%0,%1":"+r"(DEV_TIMER->TIMER[chx].CTL):"i"(0UL));
}

/**
* @brief      	TIMER通道重新开始计数
* @details		none
* @param		chx			  ：TIMER通道号 参数范围0-1
* @return		none
* @note			调用该函数后，状态不变，计数值清零
*/
__STATIC_FORCEINLINE void timer_restart(uint32_t chx)
{
	__asm__ volatile("bseti %0,%0,%1":"+r"(DEV_TIMER->TIMER[chx].CTL):"i"(3UL));
}
/**
* @brief      	TIMER通道停止运行
* @details		none
* @param		chx			  ：TIMER通道号 参数范围0-1
* @return		none
* @note			调用该函数后，TIMER通道状态进入暂停态TIMER_State_Paused
* @note			捕获模式下暂停，当捕获事件到达，仍会产生捕获pending，但捕获值为暂停时的值
*/
__STATIC_FORCEINLINE void timer_pause(uint32_t chx)
{
	__asm__ volatile("bseti %0,%0,%1":"+r"(DEV_TIMER->TIMER[chx].CTL):"i"(27UL));
}
/**
* @brief      	TIMER通道恢复运行
* @details		恢复由timer_pause()暂停的通道
* @param		chx			  ：TIMER通道号 参数范围0-1
* @return		none
* @note			调用该函数后，TIMER通道状态进入运行态TIMER_State_Running
*/
__STATIC_FORCEINLINE void timer_resume(uint32_t chx)
{
	__asm__ volatile("bclri %0,%0,%1":"+r"(DEV_TIMER->TIMER[chx].CTL):"i"(27UL));
}
/**
* @brief      	TIMER通道运行终止
* @details		none
* @param		chx			  ：TIMER通道号 参数范围0-1
* @return		none
* @note			调用该函数后，TIMER通道状态进入初始态TIMER_State_Inited
*/
__STATIC_FORCEINLINE void timer_abort(uint32_t chx)
{
	__asm__ volatile("bclri %0,%0,%1":"+r"(DEV_TIMER->TIMER[chx].CTL):"i"(0UL));
	__asm__ volatile("bclri %0,%0,%1":"+r"(DEV_TIMER->TIMER[chx].CTL):"i"(27UL));
}

/**
* @brief      	获取TIMER通道状态
* @details		none
* @param		chx	：TIMER通道号 参数范围0-1
* @return		TIMER通道当前状态，值范围timer_state_t
* @note			TIMER_State_Inited时，可调用timer_start(),timer_deinit()，无效调用timer_init(),timer_abort(),timer_pause(),timer_resume();
* 				TIMER_State_Reset时，可调用timer_init()，不可调用timer_start()，无效调用timer_deinit()，timer_abort(),timer_pause(),timer_resume();
* 				TIMER_State_Running时，可调用timer_abort(),timer_pause()，不可调用timer_init(),timer_deinit()函数，无效调用timer_start(),timer_resume();
* 				TIMER_State_Paused时，可调用timer_resume()，不可调用timer_init(),timer_deinit(),timer_abort()函数，无效调用timer_pause();
*/
timer_state_t timer_get_state(uint32_t chx);

/**
* @brief      	设置TIMER通道计数溢出值
* @details		none
* @param		chx			：TIMER通道号 参数范围0-1
* 				counter		：计数溢出值，范围0xffffffff
* @return		none
* @note			none
*/
__STATIC_FORCEINLINE void timer_set_counter(uint32_t chx,uint32_t counter)
{
	DEV_TIMER->TIMER[chx].LEN = counter;
}
/**
* @brief      	获取TIMER通道设置计数溢出值
* @details		none
* @param		chx			：TIMER通道号 参数范围0-1
* @return		计数溢出值
* @note			none
*/
__STATIC_FORCEINLINE uint32_t timer_get_counter(uint32_t chx)
{
	return DEV_TIMER->TIMER[chx].LEN;
}
/**
* @brief      	获取TIMER通道当前计数值
* @details		none
* @param		chx			：TIMER通道号 参数范围0-1
* @return		当前计数值
* @note			none
*/
__STATIC_FORCEINLINE uint32_t timer_get_current(uint32_t chx)
{
	return DEV_TIMER->TIMER[chx].VAL;
}
/**
* @brief      	获取TIMER通道当前捕获值
* @details		none
* @param		chx			：TIMER通道号 参数范围0-1
* @return		当前捕获值
* @note			在PD.Capturex置位时更新
*/
__STATIC_FORCEINLINE uint32_t timer_get_capture(uint32_t chx)
{
	return DEV_TIMER->TIMER[chx].CAP;
}
/**
* @brief      	设置TIMER通道捕获模式开始方式
* @details		none
* @param		chx			：TIMER通道号 参数范围0-1
* 				start_type  ：开始捕获方式，参数timer_capture_start_t
* 					- TIMER_Capture_Start_Software  ：当timer_start调用，捕获计数开始
* 					- TIMER_Capture_Start_Event		：当timer_start调用后，等到第一个事件达到开始计数
* @return		none
* @note			只有捕获模式有效
*/
__STATIC_FORCEINLINE void timer_capture_set_start_type(uint32_t chx,timer_capture_start_t start_type)
{
	DEV_TIMER->TIMER[chx].CTL_f.CAP_START = start_type;
}
/**
* @brief      	TIMER通道中断使能
* @details		none
* @param		chx			：TIMER通道号 参数范围0-1
* 				it_type		：中断类型
* 					- TIMER_Counter_IT 计数值溢出中断
*					- TIMER_Capture_IT 捕获模式事件发生中断
* @return		none
* @note			中断使能只影响中断服务函数进入，不影响pending的产生
*/
__STATIC_FORCEINLINE void timer_irq_enable(uint32_t chx,timer_it_type_t it_type)
{
	if (__builtin_constant_p(chx))
	{
		__asm__ volatile("bseti %0,%0,%1":"+r"(DEV_TIMER->IE):"i"(chx+it_type));
	}
	else
	{
		__asm__ volatile("bset %0,%0,%1":"+r"(DEV_TIMER->IE):"r"(chx+it_type));
	}
}
/**
* @brief      	TIMER通道中断失能
* @details		none
* @param		chx			：TIMER通道号 参数范围0-1
* 				it_type		：中断类型
* 					- TIMER_Counter_IT 计数值溢出中断
*					- TIMER_Capture_IT 捕获模式时事件发生中断
* @return		none
* @note			中断失能只影响中断服务函数进入，不影响pending的产生
*/
__STATIC_FORCEINLINE void timer_irq_disable(uint32_t chx,timer_it_type_t it_type)
{
	if (__builtin_constant_p(chx))
	{
		__asm__ volatile("bclri %0,%0,%1":"+r"(DEV_TIMER->IE):"i"(chx+it_type));
	}
	else
	{
		__asm__ volatile("bclr %0,%0,%1":"+r"(DEV_TIMER->IE):"r"(chx+it_type));
	}
}
/**
* @brief      	TIMER通道中断pending状态获取
* @details		none
* @param		chx			：TIMER通道号 参数范围0-1
* 				it_type		：中断类型
* 					- TIMER_Counter_IT 计数值溢出中断
*					- TIMER_Capture_IT 捕获模式事件发生中断
* @return		- set 对应中断pending置位
* 				- reset 对用中断pending未置位
* @note			none
*/
__STATIC_FORCEINLINE soc_set_t timer_irq_get_flag(uint32_t chx,timer_it_type_t it_type)
{
	register uint32_t __irq_flag=0;
	if (__builtin_constant_p(chx) && __builtin_constant_p(it_type))
	{
		__asm__ volatile("bexti %0,%1,%2":"=r"(__irq_flag):"r"(DEV_TIMER->PD),"i"(chx+it_type));
	}
	else
	{
		__asm__ volatile("bext %0,%1,%2":"=r"(__irq_flag):"r"(DEV_TIMER->PD),"r"(chx+it_type));
	}
	return __irq_flag?Set:Reset;
}
/**
* @brief      	TIMER通道中断pending状态清除
* @details		none
* @param		chx			：TIMER通道号 参数范围0-1
* 				it_type		：中断类型
* 					- TIMER_Counter_IT 计数值溢出中断
*					- TIMER_Capture_IT 捕获模式事件发生中断
* @return		none
* @note			none
*/
__STATIC_FORCEINLINE void timer_irq_clear_flag(uint32_t chx,timer_it_type_t it_type)
{
	DEV_TIMER->PD = 1UL<<(it_type+chx);
}

/**
* @brief      	TIMER通道捕获模式DMA请求使能
* @details		指定DMA的请求源
* @param		chx			：TIMER通道号 参数范围0-1
* @return		none
* @note			none
*/
__STATIC_FORCEINLINE void timer_capture_dma_enable(uint32_t chx)
{
	if (__builtin_constant_p(chx))
	{
		__asm__ volatile("bseti %0,%0,%1":"+r"(DEV_TIMER->IE):"i"(chx+16UL));
	}
	else
	{
		__asm__ volatile("bset %0,%0,%1":"+r"(DEV_TIMER->IE):"r"(chx+16UL));
	}
}

#endif
