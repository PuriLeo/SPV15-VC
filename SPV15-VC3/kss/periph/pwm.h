/**
* @file  		pwm.h
* @brief     	提供pwm功能API
* @details		包含PWM：占空比模式，呼吸模式
* 				中断管理
* 					单个PWM输出中断
* 					多个PWM输出中断
* @author      	Aamu
* @date        	2023-06-02 09:38
* @version     	V0.0
* @copyright    Copyright (c) 2017-2023  SpaceTouch Inc.
*/
#ifndef __PERIPH_PWM_H__
#define __PERIPH_PWM_H__

#include "platform.h"
typedef enum
{
	PWM0 = 0x10003UL,
	PWM1 = 0x2000cUL,
	PWM2 = 0x40030UL,
	PWM3 = 0x800c0UL,
}pwm_channel_t;

typedef enum
{
	PWM_Clock_OSCPMU = DEV_CMU_PWMnCLK_SEL_OSC_PMU,
	PWM_Clock_OSCAUDIO = DEV_CMU_PWMnCLK_SEL_OSC_AUDIO,
	PWM_Clock_OSCCORE = DEV_CMU_PWMnCLK_SEL_OSC_CORE,
	PWM_Clock_EXTCLK = DEV_CMU_PWMnCLK_SEL_EXT_CLK
}pwm_source_clk_t;

typedef enum
{
	PWM_Period_IT = 0UL,//单个PWM输出中断
	PWM_Number_IT = 8UL,//多个PWM输出中断。对于占比模式需要配置NUMBER，对于呼吸模式，整个呼吸过程产生该中断
}pwm_it_type_t;

/**
* @brief      	PWM通道时钟设置
* @details		none
* @param		PWMx		 ：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* 				source_clk	 ：source_clk可选时钟源，参数选pwm_source_clk_t
* 				div			 :时钟分频系数，范围1-8192
* @return		none
* @note			none
*/
AS_DRIVER
void pwm_clock_set(pwm_channel_t PWMx,pwm_source_clk_t source_clk,uint32_t div);

/**
* @brief      	PWM通道占空比模式初始化
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* 				period	 		：PWM 周期cycles，参数范围1-256
* 				duty			：PWM 高电平cycles，参数范围0-256
* 				idle_polarity	：未调用pwm_start函数时，PWM输出极性，范围soc_set_t
* 				number			：产生PWM_Number_IT的PWM输出数量，范围1-64
* @return		none
* @note			none
*/
AS_DRIVER
void pwm_duty_mode_init(pwm_channel_t PWMx,uint32_t period,uint32_t duty,soc_set_t idle_polarity,uint32_t number);

/**
* @brief      	PWM通道占空比模式参数设置
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* 				period	 		：PWM 周期cycles，参数范围1-256
* 				duty			：PWM 高电平cycles，参数范围0-256
* @return		none
* @note			pwm_duty_mode_init函数后有效
*/
void pwm_duty_mode_set(pwm_channel_t PWMx,uint32_t period,uint32_t duty);

/**
* @brief      	PWM通道去初始化
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* @return		none
* @note			none
*/
AS_DRIVER
void pwm_deinit(pwm_channel_t PWMx);

/**
* @brief      	PWM通道开始输出pwm
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* @return		none
* @note			none
*/
void pwm_start(pwm_channel_t PWMx);

/**
* @brief      	PWM通道停止输出pwm
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* @return		none
* @note			none
*/
void pwm_abort(pwm_channel_t PWMx);

/**
* @brief      	PWM通道中断使能
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* 				it_type			：中断类型，参数范围pwm_it_type_t
* 					- PWM_Period_IT 单个PWM输出中断
* 					- PWM_Number_IT 多个PWM输出中断，对于占比模式需要配置NUMBER，对于呼吸模式，整个呼吸过程产生该中断
* @return		none
* @note			none
*/
void pwm_irq_enable(pwm_channel_t PWMx,pwm_it_type_t it_type);

/**
* @brief      	PWM通道中断失能
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* 				it_type			：中断类型，参数范围pwm_it_type_t
* 					- PWM_Period_IT 单个PWM输出中断
* 					- PWM_Number_IT 多个PWM输出中断，对于占比模式需要配置NUMBER，对于呼吸模式，整个呼吸过程产生该中断
* @return		none
* @note			none
*/
void pwm_irq_disable(pwm_channel_t PWMx,pwm_it_type_t it_type);

/**
* @brief      	获取PWM通道中断pending
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* 				it_type			：中断类型，参数范围pwm_it_type_t
* 					- PWM_Period_IT 单个PWM输出中断
* 					- PWM_Number_IT 多个PWM输出中断，对于占比模式需要配置NUMBER，对于呼吸模式，整个呼吸过程产生该中断
* @return		none
* @note			none
*/
soc_set_t pwm_irq_get_flag(pwm_channel_t PWMx,pwm_it_type_t it_type);

/**
* @brief      	清除PWM通道中断pending
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* 				it_type			：中断类型，参数范围pwm_it_type_t
* 					- PWM_Period_IT 单个PWM输出中断
* 					- PWM_Number_IT 多个PWM输出中断，对于占比模式需要配置NUMBER，对于呼吸模式，整个呼吸过程产生该中断
* @return		none
* @note			none
*/
void pwm_irq_clear_flag(pwm_channel_t PWMx,pwm_it_type_t it_type);

/**
* @brief        PWM中断处理函数
* @details		none
* @param		none
* @return		none
* @note			需要在pwm_irq_entry中调用
*/
__attribute__((weak)) void pwm_irq_handler();

#endif
