/*
 * pwm.c
 * PWM APIs
 *
 * Change Logs:
 * Date         Author      Notes
 * 2023-06-02   L.T.    	First version
 * 2024-08-26	Q.Z.		Modified for code size
 */

#include "pwm.h"
#include "gpio.h"
#include "../../common/board.h"

#define PWM_FUNC_LOOP_UNROLLING 0


#if __USE_PWM0> 0
	#ifndef PWM0_PIN
		#error("Please define PWM0_PIN at file <board.h>.")
	#else
		#ifndef PWM0_PIN_MFP
			#error("Please define PWM0_PIN_MFP at file <board.h>.")
		#endif
		#ifdef SWM_L_PIN
		#error"SWM_L_PIN and PWM0_PIN cannot be defined simultaneously"
		#endif
	#endif
#endif


#if __USE_PWM1> 0
	#ifndef PWM1_PIN
		#error("Please define PWM1_PIN at file <board.h>.")
	#else
		#ifndef PWM1_PIN_MFP
			#error("Please define PWM1_PIN_MFP at file <board.h>.")
		#endif
		#ifdef SWM_R_PIN
		#error"SWM_R_PIN and PWM1_PIN cannot be defined simultaneously"
		#endif
	#endif
#endif

#if __USE_PWM2> 0
	#ifndef PWM2_PIN
		#error("Please define PWM2_PIN at file <board.h>.")
	#else
		#ifndef PWM2_PIN_MFP
			#error("Please define PWM2_PIN_MFP at file <board.h>.")
		#endif
	#endif
#endif

#if __USE_PWM3> 0
	#ifndef PWM3_PIN
		#error("Please define PWM3_PIN at file <board.h>.")
	#else
		#ifndef PWM3_PIN_MFP
			#error("Please define PWM3_PIN_MFP at file <board.h>.")
		#endif
	#endif
#endif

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
void pwm_clock_set(pwm_channel_t PWMx,pwm_source_clk_t source_clk,uint32_t div)
{
	DEV_CMU->CLKEN0_f.PWM = 1;
	DEV_RMU->RSTEN0_f.PWM = 1;
	register uint32_t reg_val = source_clk|((div-1)<<4)|DEV_CMU_PWMnCLK_EN_ENABLE;
#if (PWM_FUNC_LOOP_UNROLLING == 1)
	if((PWMx&PWM0)!=Reset) {DEV_CMU->PWMnCLK[0] = reg_val;}
	if((PWMx&PWM1)!=Reset) {DEV_CMU->PWMnCLK[1] = reg_val;}
	if((PWMx&PWM2)!=Reset) {DEV_CMU->PWMnCLK[2] = reg_val;}
	if((PWMx&PWM3)!=Reset) {DEV_CMU->PWMnCLK[3] = reg_val;}
#else
	register uint32_t ch_select = (uint32_t)PWMx >> 16;
	for(int32_t i=0; i<4; i++) {
		if(_rv32_bext(ch_select, i)) {
			DEV_CMU->PWMnCLK[i] = reg_val;
		}
	}
#endif
}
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
void pwm_duty_mode_init(pwm_channel_t PWMx,uint32_t period,uint32_t duty,soc_set_t idle_polarity,uint32_t number)
{
#if __USE_PWM0
	#ifdef PWM0_PIN
		#ifdef PWM0_PIN_MFP
			DEV_GPIO->CTL[PWM0_PIN] = PWM0_PIN_MFP;
		#endif
	#endif
#endif
#if __USE_PWM1
	#ifdef PWM1_PIN
		#ifdef PWM1_PIN_MFP
			DEV_GPIO->CTL[PWM1_PIN] = PWM1_PIN_MFP;
		#endif
	#endif
#endif
#if __USE_PWM2
	#ifdef PWM2_PIN
		#ifdef PWM2_PIN_MFP
			DEV_GPIO->CTL[PWM2_PIN] = PWM2_PIN_MFP;
		#endif
	#endif
#endif

#if __USE_PWM3
	#ifdef PWM3_PIN
		#ifdef PWM3_PIN_MFP
			DEV_GPIO->CTL[PWM3_PIN] = PWM3_PIN_MFP;
		#endif
	#endif
#endif
	register uint32_t reg_en = 0;
	register uint32_t reg_val= 0;
	reg_val = DEV_PWM_CTL_DutyMode_EN|
			DEV_PWM_CTL_DutyMode_MODE_NORMALMODE|
			(idle_polarity<<4)|
			((period-1)<<8)|
			(duty<<16)|
			((number-1)<<26);

#if (PWM_FUNC_LOOP_UNROLLING == 1)
	if((PWMx&PWM0)!=Reset) {DEV_PWM->CTL[0] = reg_val;reg_en|=0x10001UL;}
	if((PWMx&PWM1)!=Reset) {DEV_PWM->CTL[1] = reg_val;reg_en|=0x20004UL;}
	if((PWMx&PWM2)!=Reset) {DEV_PWM->CTL[2] = reg_val;reg_en|=0x40010UL;}
	if((PWMx&PWM3)!=Reset) {DEV_PWM->CTL[3] = reg_val;reg_en|=0x80040UL;}
#else
	register uint32_t ch_select = (uint32_t)PWMx >> 16;
	reg_en = _rv_andn(PWMx, 0xAA);
	for(int32_t i=0; i<4; i++) {
		if(_rv32_bext(ch_select, i)) {
			DEV_PWM->CTL[i] = reg_val;
		}
	}
#endif

	DEV_PWM->EN = reg_en;
}

/**
* @brief      	PWM通道占空比模式参数设置
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* 				period	 		：PWM 周期cycles，参数范围1-256
* 				duty			：PWM 高电平cycles，参数范围0-256
* @return		none
* @note			pwm_duty_mode_init函数后有效
*/
void pwm_duty_mode_set(pwm_channel_t PWMx,uint32_t period,uint32_t duty)
{
	register uint32_t reg_val=0;
#if (PWM_FUNC_LOOP_UNROLLING == 1)
	if((PWMx&PWM0)!=Reset)
	{
		reg_val = DEV_PWM->CTL[0];
		reg_val &= ~(DEV_PWM_CTL_DutyMode_LEN_MASK|DEV_PWM_CTL_DutyMode_DUTY_MASK);
		reg_val |= ((period-1)<<8)|(duty<<16);
		DEV_PWM->CTL[0] = reg_val;
	}
	if((PWMx&PWM1)!=Reset)
	{
		reg_val = DEV_PWM->CTL[1];
		reg_val &= ~(DEV_PWM_CTL_DutyMode_LEN_MASK|DEV_PWM_CTL_DutyMode_DUTY_MASK);
		reg_val |= ((period-1)<<8)|(duty<<16);
		DEV_PWM->CTL[1] = reg_val;
	}
	if((PWMx&PWM2)!=Reset)
	{
		reg_val = DEV_PWM->CTL[2];
		reg_val &= ~(DEV_PWM_CTL_DutyMode_LEN_MASK|DEV_PWM_CTL_DutyMode_DUTY_MASK);
		reg_val |= ((period-1)<<8)|(duty<<16);
		DEV_PWM->CTL[2] = reg_val;
	}
	if((PWMx&PWM3)!=Reset)
	{
		reg_val = DEV_PWM->CTL[3];
		reg_val &= ~(DEV_PWM_CTL_DutyMode_LEN_MASK|DEV_PWM_CTL_DutyMode_DUTY_MASK);
		reg_val |= ((period-1)<<8)|(duty<<16);
		DEV_PWM->CTL[3] = reg_val;
	}
#else
	register uint32_t ch_select = (uint32_t)PWMx >> 16;
	register uint32_t reg_val_mask = ~(DEV_PWM_CTL_DutyMode_LEN_MASK|DEV_PWM_CTL_DutyMode_DUTY_MASK);
	register uint32_t reg_val_new = ((period-1)<<8)|(duty<<16);
	for(int32_t i=0; i<4; i++) {
		if(_rv32_bext(ch_select, i)) {
			reg_val = DEV_PWM->CTL[i] & reg_val_mask;
			reg_val |= reg_val_new;
			DEV_PWM->CTL[i] = reg_val;
		}
	}
#endif
}

/**
* @brief      	PWM通道去初始化
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* @return		none
* @note			none
*/
AS_DRIVER
void pwm_deinit(pwm_channel_t PWMx)
{
#if __USE_PWM1
	#ifdef PWM0_PIN
		DEV_GPIO->CTL[PWM0_PIN] = 0;
	#endif
#endif
#if __USE_PWM1
	#ifdef PWM1_PIN
		DEV_GPIO->CTL[PWM1_PIN] = 0;
	#endif
#endif
#if __USE_PWM2
	#ifdef PWM2_PIN
		DEV_GPIO->CTL[PWM2_PIN] = 0;
	#endif
#endif
#if __USE_PWM3
	#ifdef PWM3_PIN
		DEV_GPIO->CTL[PWM3_PIN] = 0;
	#endif
#endif

#if (PWM_FUNC_LOOP_UNROLLING == 1)
	if((PWMx&PWM0)!=Reset) {DEV_PWM->CTL[0] = Reset;}
	if((PWMx&PWM1)!=Reset) {DEV_PWM->CTL[1] = Reset;}
	if((PWMx&PWM2)!=Reset) {DEV_PWM->CTL[2] = Reset;}
	if((PWMx&PWM3)!=Reset) {DEV_PWM->CTL[3] = Reset;}
#else
	register uint32_t ch_select = (uint32_t)PWMx >> 16;
	for(int32_t i=0; i<4; i++) {
		if(_rv32_bext(ch_select, i)) {
			DEV_PWM->CTL[i] = Reset;
		}
	}
#endif
}

/**
* @brief      	PWM通道开始输出pwm
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* @return		none
* @note			none
*/
void pwm_start(pwm_channel_t PWMx)
{
	DEV_PWM->EN = PWMx;
}

/**
* @brief      	PWM通道停止输出pwm
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* @return		none
* @note			none
*/
void pwm_abort(pwm_channel_t PWMx)
{
	DEV_PWM->EN = PWMx & 0xf0055UL;
}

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
void pwm_irq_enable(pwm_channel_t PWMx,pwm_it_type_t it_type)
{
	register uint32_t reg_val=0;
#if (PWM_FUNC_LOOP_UNROLLING == 1)
	if((PWMx&PWM0)!=Reset) {reg_val |= 1UL<<it_type;}
	if((PWMx&PWM1)!=Reset) {reg_val |= 1UL<<(it_type+1);}
	if((PWMx&PWM2)!=Reset) {reg_val |= 1UL<<(it_type+2);}
	if((PWMx&PWM3)!=Reset) {reg_val |= 1UL<<(it_type+3);}
#else
	reg_val = (uint32_t)PWMx >> 16;
	reg_val = (reg_val << it_type);
#endif
	DEV_PWM->IE |= reg_val;
}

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
void pwm_irq_disable(pwm_channel_t PWMx,pwm_it_type_t it_type)
{
	register uint32_t reg_val=0;
#if (PWM_FUNC_LOOP_UNROLLING == 1)
	if((PWMx&PWM0)!=Reset) {reg_val |= 1UL<<it_type;}
	if((PWMx&PWM1)!=Reset) {reg_val |= 1UL<<(it_type+1);}
	if((PWMx&PWM2)!=Reset) {reg_val |= 1UL<<(it_type+2);}
	if((PWMx&PWM3)!=Reset) {reg_val |= 1UL<<(it_type+3);}
#else
	reg_val = (uint32_t)PWMx >> 16;
	reg_val = (reg_val << it_type);
#endif
	DEV_PWM->IE &= ~reg_val;
}

/**
* @brief      	获取PWM通道中断pending
* @details		none
* @param		PWMx			：PWM通道号 参数范围pwm_channel_t PWM0,PWM1,PWM2,PWM3
* 				it_type			：中断类型，参数范围pwm_it_type_t
* 					- PWM_Period_IT 单个PWM输出中断
* 					- PWM_Number_IT 多个PWM输出中断，对于占比模式需要配置NUMBER，对于呼吸模式，整个呼吸过程产生该中断
* @return		pending状态
* 					-Reset pending未置位
* 					-Set pending置位
* @note			none
*/
soc_set_t pwm_irq_get_flag(pwm_channel_t PWMx,pwm_it_type_t it_type)
{
	register uint32_t bit_val=0;
	__asm__ volatile("ctz %0,%1":"=r"(bit_val):"r"(PWMx));
	bit_val = bit_val>>1;
	return (DEV_PWM->PD & (1UL<<(it_type+bit_val)))?Set:Reset;
}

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
void pwm_irq_clear_flag(pwm_channel_t PWMx,pwm_it_type_t it_type)
{
	register uint32_t bit_val=0;
	__asm__ volatile("ctz %0,%1":"=r"(bit_val):"r"(PWMx));
	bit_val = bit_val>>1;
	DEV_PWM->PD=1UL<<(it_type+bit_val);
}

/**
* @brief        PWM中断处理函数
* @details		none
* @param		none
* @return		none
* @note			需要在pwm_irq_entry中调用
*/
__attribute__((weak)) void pwm_irq_handler()
{

}
