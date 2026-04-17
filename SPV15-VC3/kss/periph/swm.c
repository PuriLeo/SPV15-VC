/**
* @file  		swm.c
* @brief     	TBD
* @details		TBD
* @author      	Aamu
* @date        	2023-06-02 17:52
* @version     	V0.0
* @copyright    Copyright (c) 2017-2023  SpaceTouch Inc.
*/
#include "swm.h"
#include "gpio.h"
#include "../../common/board.h"

#if __USE_SWM> 0
	#ifndef SWM_L_PIN
		#error("Please define SWM_L_PIN at file <board.h>.")
	#else
		#ifndef SWM_L_PIN_MFP
			#error("Please define SWM_L_PIN_MFP at file <board.h>.")
		#endif
		#ifdef PWM0_PIN
		#error"SWM_L_PIN and PWM0_PIN cannot be defined simultaneously"
		#endif
	#endif

	#ifdef SWM_R_PIN
		#if __USE_SWM> 0
			#ifndef SWM_R_PIN_MFP
				#error("Please define SWM_R_PIN_MFP at file <board.h>.")
			#endif
			#ifdef PWM1_PIN
			#error"SWM_R_PIN and PWM1_PIN cannot be defined simultaneously"
			#endif
		#endif
	#endif
#endif



/**
* @brief      	SWM通道时钟设置
* @details		none
* @param		source_clk	 ：source_clk可选时钟源，参数选swm_source_clk_t
* 				div			 :时钟分频系数，范围1-8192
* 				low_duty	 ：时钟低电平占比数量，参数范围1-div
* @return		none
* @note			none
*/
AS_DRIVER
void swm_clock_set(swm_source_clk_t source_clk,uint32_t div,uint32_t low_duty)
{
	DEV_CMU->CLKEN0_f.PWM = 1;
	DEV_RMU->RSTEN0_f.PWM = 1;
	DEV_CMU->PWMnCLK[0] = DEV_CMU_PWMnCLK_EN_ENABLE|
						  source_clk|
						  ((div-1)<<4)|
						  DEV_CMU_PWMnCLK_DUTY_MODE_ENABLE|
						  ((low_duty-1)<<18);
}

/**
* @brief      	SWM模式初始化
* @details		none
* @param		soft_parameter	 ：swm参数，参数范围swm_parameter_t
* @return		none
* @note			none
*/
AS_DRIVER
void swm_init(swm_parameter_t *soft_parameter)
{

#if __USE_SWM> 0
	#ifdef SWM_L_PIN
		#ifdef SWM_L_PIN_MFP
			DEV_GPIO->CTL[SWM_L_PIN] = SWM_L_PIN_MFP;
		#endif
	#endif


	#ifdef SWM_R_PIN
		#ifdef SWM_R_PIN_MFP
			DEV_GPIO->CTL[SWM_R_PIN] = SWM_R_PIN_MFP;
		#endif
	#endif
#endif


	DEV_PWM->CTL[0] = DEV_PWM_CTL_SoftMode_EN|
					  DEV_PWM_CTL_SoftMode_MODE_SOFTMODE|
					  soft_parameter->data_width|
					  ((soft_parameter->data_repeat-1)<<8)|
					  soft_parameter->data_format|
					  (soft_parameter->continue_en<<14)|
					  soft_parameter->data_type|
					  soft_parameter->idle_polarity|
					  soft_parameter->data_signal_format|
					  (soft_parameter->modulate_en<<26)|
					  (soft_parameter->data_threshold<<16)|
					  soft_parameter->mode;
}

/**
* @brief      	SWM通道初始化
* @details		none
* @param		idle_polarity	 ：初始化后，空闲极性
* @return		none
* @note			none
*/
AS_DRIVER
void swm_pdm_init(soc_set_t idle_polarity)
{
	DEV_PWM->CTL[0] = DEV_PWM_CTL_PDMMode_EN|
					  DEV_PWM_CTL_PDMMode_MODE_PDMMODE|
					  (idle_polarity<<4);

}

/**
* @brief      	向SWM的fifo中写数据
* @details		none
* @param		data	 ：需要写入的数据
* @return		none
* @note			none
*/
void swm_write_data(uint32_t data)
{
	DEV_PWM->PWM0_TX_DAT = data;
}

/**
* @brief      	获取SWM的fifo状态
* @details		none
* @param		data	 ：需要写入的数据
* @return		0：非空非满
* 				1：满
* 				2：空
* @note			none
*/
uint32_t swm_get_write_state()
{
	return DEV_PWM->PWM0_STA&(DEV_PWM_PWM0_STA_EMPTY|DEV_PWM_PWM0_STA_FULL);
}

/**
* @brief      	SWM的去初始化
* @details		none
* @param		none
* @return		none
* @note			none
*/
AS_DRIVER
void swm_deinit()
{
	DEV_PWM->CTL[0] = 0;
}




/**
* @brief      	清除SWM中断pending
* @details		none
* @param		it_type		：中断类型
* 					- SWM_Fifo_Threshold_IT：fifo阈值中断，触发阈值data_threshold控制
* 					- SWM_Fifo_Overflow_IT: fifo上溢中断
* 					- SWM_Fifo_Underflow_IT：fifo下溢中断
* 					- SWM_Fifo_End_IT：出书一个PWM后中断
* @return		none
* @note			none
*/
void swm_irq_clear_flag(swm_it_type_t it_type)
{
	DEV_PWM->PD = it_type;
}

/**
* @brief        SWM中断处理函数
* @details		none
* @param		none
* @return		none
* @note			需要在pwm_irq_entry中调用
*/
__attribute__((weak))
void swm_irq_handler()
{

}
