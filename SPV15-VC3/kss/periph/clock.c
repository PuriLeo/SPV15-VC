/*
 * clock.c
 *
 *  Created on: May 31, 2023
 *      Author: QzThrone
 */

#include "clock.h"

static const uint8_t clk_div_tab[8] = {
    1,2,4,8,12,16,24,32
};


/**
 * @brief 配置SYSCLK。
 * @param sel: 配置SYSCLK时钟源，通过枚举定义sysclk_source_sel_t选择。
 * @param div: 配置SYSCLK时钟源分频系数，通过枚举定义clock_source_div_t选择。
 * @return 无
 */
AS_DRIVER void clock_sysclk_set(sysclk_source_sel_t sel, clock_source_div_t div)
{
	DEV_CMU->SYSCLK = sel|(div<<4);
	uint32_t val;
	switch(sel)
	{
		case Sysclk_Sel_Osc_Audio:
			val = SoC_Runtime->Osc_Audio_Frequency;
			break;
		case Sysclk_Sel_Osc_Core:
			val = SoC_Runtime->Osc_Core_Frequency;
			break;
		case Sysclk_Sel_Ext_Clk:
			val = SoC_Runtime->Extclk_Frequency;
			break;
		default:
			__builtin_unreachable();
	}
	val = val/clk_div_tab[div];
	SoC_Runtime->Sysclk_Frequency = val;
}

/**
 * @brief 配置OSC CORE频率（有限选择）。
 * @param freq:		OSC CORE频率设置，通过枚举定义osc_core_frequency_t选择。
 * @return 设置成功与否: 0表示设置成功，-1表示设置失败：EFUSE对应位置trim数据无效。
 */
AS_DRIVER int32_t clock_osc_core_set(osc_core_frequency_t freq)
{
	register uint32_t val;
	val = DEV_CHIP->OTP_DATA5;
	val = val >> (freq << 3);
	if(_rv32_bext(val, 7)) {
		DEV_OSC->CORE_CTL_f.TRIM = (val & 0x7F);
		SoC_Runtime->Osc_Core_Frequency = (100 + 20*freq)*1000000;
		val = DEV_CMU->SYSCLK;
		if((val & 0x3) == Sysclk_Sel_Osc_Core) {
			clock_sysclk_set(Sysclk_Sel_Osc_Core, (val>>4) & 0x7);
		}
		return 0;
	}
	else {
		return -1;
	}
}

/**
 * @brief 配置OSC AUDIO频率（有限选择）。
 * @param freq:	OSC AUDIO频率设置，通过枚举定义osc_audio_frequency_t选择。
 * @return 设置成功与否: 0表示设置成功，-1表示设置失败：EFUSE对应位置trim数据无效。
 */
AS_DRIVER int32_t clock_osc_audio_set(osc_audio_frequency_t freq)
{
	register uint32_t val;
	if(freq == OSC_Audio_Frequency_Limited) {
		val = DEV_CHIP->OTP_DATA5;
		if(_rv32_bext(val, 7)) {
			DEV_OSC->AUDIO_CTL_f.TRIM = (val & 0x3F);
			SoC_Runtime->Osc_Audio_Frequency = 45158400;
		}
		else {
			return -1;
		}
	}
	else if(OSC_Audio_Frequency_Default) {
		val = DEV_CHIP->OTP_DATA2 >> 16;
		if(_rv32_bext(val, 6)) {
			DEV_OSC->AUDIO_CTL_f.TRIM = (val & 0x3F);
			SoC_Runtime->Osc_Audio_Frequency = 49152000;
		}
		else {
			return -1;
		}
	}
	val = DEV_CMU->SYSCLK;
	if((val & 0x3) == Sysclk_Sel_Osc_Audio) {
		clock_sysclk_set(Sysclk_Sel_Osc_Audio, (val>>4) & 0x7);
	}
	return 0;
}

/**
 * @brief 将指定GPIO端口配置为外部时钟信号EXT CLK输入口。
 * @param pin: 			GPIO端口号，通过枚举定义gpio_pin_t选择。
 * @param pull: 		GPIO端口上/下拉选择，通过枚举定义gpio_pin_pull_t选择。
 * @param freq:			外部时钟信号频率(Hz)。
 * @return 无
 */
inline void clock_extclk_set(gpio_pin_t pin, gpio_mode_t mode, uint32_t freq)
{
	gpio_init_pin(pin, mode);
	DEV_GPIO->ECLK = pin;
	SoC_Runtime->Extclk_Frequency = freq;
}

