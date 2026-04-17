/*
 * clock.h
 *
 *  Created on: May 31, 2023
 *      Author: QzThrone
 */

#ifndef PERIPH_CLOCK_H_
#define PERIPH_CLOCK_H_

#include "platform.h"
#include "gpio.h"

typedef enum
{
  Sysclk_Sel_Osc_Audio = 0ul,
  Sysclk_Sel_Osc_Core  = 1ul,
  Sysclk_Sel_Ext_Clk   = 3ul
} sysclk_source_sel_t;

typedef enum
{
  Clock_Source_Div_1   = 0ul,
  Clock_Source_Div_2   = 1ul,
  Clock_Source_Div_4   = 2ul,
  Clock_Source_Div_8   = 3ul,
  Clock_Source_Div_12  = 4ul,
  Clock_Source_Div_16  = 5ul,
  Clock_Source_Div_24  = 6ul,
  Clock_Source_Div_32  = 7ul
} clock_source_div_t;

typedef enum
{
  OSC_Core_Frequency_120MHz = 1ul,
  OSC_Core_Frequency_140MHz	= 2ul,
  OSC_Core_Frequency_160MHz	= 3ul
} osc_core_frequency_t;

typedef enum
{
  OSC_Audio_Frequency_Default 	= 0ul,		// 支持8/12/16/24/32/48KHz采样率音频在DSM模块原生播放
  OSC_Audio_Frequency_Limited	= 1ul		// 仅支持11.025/22.05/44.1KHz采样率音频在DSM模块原生播放，慎用！
} osc_audio_frequency_t;


int32_t clock_osc_core_set(osc_core_frequency_t freq);

/**
 * @brief 开启OSC CORE时钟源。
 * @return 无
 */
__STATIC_FORCEINLINE void clock_osc_core_enable()
{
	DEV_OSC->CORE_CTL_f.EN = 1;
}

/**
 * @brief 关闭OSC CORE时钟源。
 * @return 无
 */
__STATIC_FORCEINLINE void clock_osc_core_disable()
{
	__asm__ volatile("bclri %0, %1, %2"
					: "=r"(DEV_OSC->CORE_CTL)
					: "r"(DEV_OSC->CORE_CTL), "i"(8)
					);
}


int32_t clock_osc_audio_set(osc_audio_frequency_t freq);

/**
 * @brief 开启OSC AUDIO时钟源。
 * @return 无
 */
__STATIC_FORCEINLINE void clock_osc_audio_enable()
{
	DEV_OSC->AUDIO_CTL_f.EN = 1;	
}

/**
 * @brief 关闭OSC CORE时钟源。
 * @return 无
 */
__STATIC_FORCEINLINE void clock_osc_audio_disable()
{
	__asm__ volatile("bclri %0, %1, %2"
					: "=r"(DEV_OSC->AUDIO_CTL)
					: "r"(DEV_OSC->AUDIO_CTL), "i"(8)
					);		
}

void clock_extclk_set(gpio_pin_t pin, gpio_mode_t mode, uint32_t freq);

/**
 * @brief 开启外部时钟源EXT CLK输入。
 * @return 无
 */
__STATIC_FORCEINLINE void clock_extclk_enable()
{
	DEV_GPIO->ECLK_f.EN = 1;
}

/**
 * @brief 关闭外部时钟源EXT CLK输入。
 * @return 无
 */
__STATIC_FORCEINLINE void clock_extclk_disable()
{
	__asm__ volatile("bclri %0, %1, %2"
					: "=r"(DEV_GPIO->ECLK)
					: "r"(DEV_GPIO->ECLK), "i"(8)
					);
}

void clock_sysclk_set(sysclk_source_sel_t sel, clock_source_div_t div);

/**
 * @brief 配置NORCLK。
 * @param div: 配置NORCLK时钟源分频系数，通过枚举定义clock_source_div_t选择。
 * @return 无
 * @note NORCLK的时钟源固定为SYSCLK
 */
__STATIC_FORCEINLINE void clock_norclk_set(clock_source_div_t div)
{
	DEV_CMU->NORCLK = (div<<4);
}



#endif /* PERIPH_CLOCK_H_ */
