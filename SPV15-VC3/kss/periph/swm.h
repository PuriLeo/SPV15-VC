/**
* @file  		swm.h
* @brief     	TBD
* @details		TBD
* @author      	Aamu
* @date        	2023-06-02 17:52
* @version     	V0.0
* @copyright    Copyright (c) 2017-2023  SpaceTouch Inc.
*/
#ifndef __PERIPH_SWM_H__
#define __PERIPH_SWM_H__

#include "platform.h"

typedef enum
{
	SWM_Clock_OSCPMU = DEV_CMU_PWMnCLK_SEL_OSC_PMU,
	SWM_Clock_OSCAUDIO = DEV_CMU_PWMnCLK_SEL_OSC_AUDIO,
	SWM_Clock_OSCCORE = DEV_CMU_PWMnCLK_SEL_OSC_CORE,
	SWM_Clock_EXTCLK = DEV_CMU_PWMnCLK_SEL_EXT_CLK
}swm_source_clk_t;

typedef enum
{
	SWM_Fifo_Threshold_IT = 16,//DEV_PWM_IE_FIFO0_THR,//fifo中还剩多少可写中断
	SWM_Fifo_Overflow_IT = 17,//DEV_PWM_IE_FIFO0_OF,
	SWM_Fifo_Underflow_IT = 18,//DEV_PWM_IE_FIFO0_UF,
	SWM_Fifo_End_IT = 23,//DEV_PWM_IE_DAT0_END,
}swm_it_type_t;

typedef enum
{
	SWM_Data_Width_5Bit=0UL<<4,
	SWM_Data_Width_6Bit=1UL<<4,
	SWM_Data_Width_7Bit=2UL<<4,
	SWM_Data_Width_8Bit=3UL<<4,
	SWM_Data_Width_9Bit=4UL<<4,
	SWM_Data_Width_10Bit=5UL<<4,
	SWM_Data_Width_11Bit=6UL<<4,
	SWM_Data_Width_12Bit=7UL<<4,
	SWM_Data_Width_13Bit=8UL<<4,
	SWM_Data_Width_14Bit=9UL<<4,
	SWM_Data_Width_15Bit=10UL<<4,
	SWM_Data_Width_16Bit=11UL<<4,
}swm_data_width_t;
typedef enum
{
	SWM_Format_1Data = DEV_PWM_CTL_SoftMode_FMT_1DATA,
	SWM_Format_2Data = DEV_PWM_CTL_SoftMode_FMT_2DATA,
	SWM_Format_3Data = DEV_PWM_CTL_SoftMode_FMT_3DATA,
	SWM_Format_4Data = DEV_PWM_CTL_SoftMode_FMT_4DATA,
}swm_data_format_t;

typedef enum
{
	SWM_Data_Hex = DEV_PWM_CTL_SoftMode_LEN_32_64_128_65536,
	SWM_Data_Dec = DEV_PWM_CTL_SoftMode_LEN_30_60_120_64000,

}swm_data_type_t;

typedef enum
{
	SWM_Soft_Single_Mode = DEV_PWM_CTL_SoftMode_OUT_FMT_SINGLEEND,
	SWM_Soft_Overturn_Mode = DEV_PWM_CTL_SoftMode_OUT_FMT_OVERTURN,
	SWM_Soft_Difference_Mode = DEV_PWM_CTL_SoftMode_OUT_FMT_DIFFERENCE,
	SWM_Soft_ClassD_Mode = DEV_PWM_CTL_SoftMode_OUT_FMT_CLASS_D
}swm_soft_mode_t;

typedef enum
{
	SWM_Data_Signal_Magnitude = DEV_PWM_CTL_SoftMode_SGN_FMT_SIGNEDMAGNITUDE,
	SWM_Data_Signal_Complement = DEV_PWM_CTL_SoftMode_SGN_FMT_SIGNEDCOMPLEMENT
}swm_signal_format_t;

typedef enum
{
	SWM_Idle_Polarity_Low = DEV_PWM_CTL_SoftMode_OUT_SET,
	SWM_Idle_Polarity_High = DEV_PWM_CTL_SoftMode_OUT_SET|DEV_PWM_CTL_SoftMode_OUT_VAL_MASK,
}swm_idle_polarity_t;

typedef struct
{
	uint32_t mode;					//swm_soft_mode_t
	uint32_t data_width;			//swm_data_width_t
	uint32_t data_format;			//swm_data_format_t
	uint32_t data_repeat;			//1-16
	uint32_t data_type;				//swm_data_type_t
	uint32_t data_signal_format;	//swm_signal_format_t
	uint32_t continue_en;			//Enable Disable
	uint32_t modulate_en;			//Enable Disable 只影响SWM_L_PIN
	uint32_t idle_polarity;			//swm_idle_polarity_t
	uint32_t data_threshold;		//产生SWM_Fifo_Threshold_IT阈值,fifo中还剩多少可写中断 1-8

}swm_parameter_t;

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
void swm_clock_set(swm_source_clk_t source_clk,uint32_t div,uint32_t low_duty);

/**
* @brief      	SWM模式初始化
* @details		none
* @param		soft_parameter	 ：swm参数，参数范围swm_parameter_t
* @return		none
* @note			none
*/
AS_DRIVER
void swm_init(swm_parameter_t *soft_parameter);

/**
* @brief      	SWM通道初始化
* @details		none
* @param		idle_polarity	 ：初始化后，空闲极性
* @return		none
* @note			none
*/
AS_DRIVER
void swm_pdm_init(soc_set_t idle_polarity);

/**
* @brief      	向SWM的fifo中写数据
* @details		none
* @param		data	 ：需要写入的数据
* @return		none
* @note			none
*/
void swm_write_data(uint32_t data);

/**
* @brief      	获取SWM的fifo状态
* @details		none
* @param		data	 ：需要写入的数据
* @return		0：非空非满
* 				1：满
* 				2：空
* @note			none
*/
uint32_t swm_get_write_state();

/**
* @brief      	SWM的去初始化
* @details		none
* @param		none
* @return		none
* @note			none
*/
AS_DRIVER
void swm_deinit();

/**
* @brief      	SWM的开始输出pwm
* @details		none
* @param		none
* @return		none
* @note			none
*/
__STATIC_FORCEINLINE void swm_start()
{

	__asm__ volatile("bseti %0, %0, %1"
					: "+r"(DEV_PWM->CTL[0])
					:"i"(3UL)
					);

}

/**
* @brief      	SWM停止输出pwm
* @details		none
* @param		none
* @return		none
* @note			none
*/
__STATIC_FORCEINLINE void swm_abort()
{

	__asm__ volatile("bclri %0, %0, %1"
					: "+r"(DEV_PWM->CTL[0])
					:"i"(3UL)
					);
}

/**
* @brief      	SWM中断使能
* @details		none
* @param		it_type		：中断类型
* 					- SWM_Fifo_Threshold_IT：fifo阈值中断，触发阈值data_threshold控制
* 					- SWM_Fifo_Overflow_IT: fifo上溢中断
* 					- SWM_Fifo_Underflow_IT：fifo下溢中断
* 					- SWM_Fifo_End_IT：出书一个PWM后中断
* @return		none
* @note			none
*/
__STATIC_FORCEINLINE void swm_irq_enable(swm_it_type_t it_type)
{

	if (__builtin_constant_p(it_type))
	{
		__asm__ volatile("bseti %0, %0, %1"
						: "+r"(DEV_PWM->IE)
						: "i"(it_type)
					 	);
	}
	else
	{
		__asm__ volatile("bset %0, %0, %1"
						: "+r"(DEV_PWM->IE)
						: "r"(it_type)
						);
	}
}

/**
* @brief      	SWM中断失能
* @details		none
* @param		it_type		：中断类型
* 					- SWM_Fifo_Threshold_IT：fifo阈值中断，触发阈值data_threshold控制
* 					- SWM_Fifo_Overflow_IT: fifo上溢中断
* 					- SWM_Fifo_Underflow_IT：fifo下溢中断
* 					- SWM_Fifo_End_IT：出书一个PWM后中断
* @return		none
* @note			none
*/
__STATIC_FORCEINLINE void swm_irq_disable(swm_it_type_t it_type)
{
	if (__builtin_constant_p(it_type))
	{
		__asm__ volatile("bclri %0, %0, %1"
						: "+r"(DEV_PWM->IE)
						:"i"(it_type)
					 	);
	}
	else
	{
		__asm__ volatile("bclr %0, %0, %1"
						: "+r"(DEV_PWM->IE)
						: "r"(it_type)
						);
	}
}

/**
* @brief      	获取SWM中断pending
* @details		none
* @param		it_type		：中断类型
* 					- SWM_Fifo_Threshold_IT：fifo阈值中断，触发阈值data_threshold控制
* 					- SWM_Fifo_Overflow_IT: fifo上溢中断
* 					- SWM_Fifo_Underflow_IT：fifo下溢中断
* 					- SWM_Fifo_End_IT：出书一个PWM后中断
* @return		pending状态
* 					-Reset pending未置位
* 					-Set pending置位
* @note			none
*/
__STATIC_FORCEINLINE soc_set_t swm_irq_get_flag(swm_it_type_t it_type)
{

	register soc_set_t rd=Reset;
	if (__builtin_constant_p(it_type))
	{
		__asm__ volatile("bexti %0, %1, %2"
						: "=r"(rd)
						: "r"(DEV_PWM->PD), "i"(it_type)
						);
	}
	else
	{
		__asm__ volatile("bext %0, %1, %2"
						: "=r"(rd)
						: "r"(DEV_PWM->PD), "r"(it_type)
						);
	}
	return rd;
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
void swm_irq_clear_flag(swm_it_type_t it_type);

/**
* @brief        SWM中断处理函数
* @details		none
* @param		none
* @return		none
* @note			需要在pwm_irq_entry中调用
*/
__attribute__((weak)) void swm_irq_handler();


/**
* @brief      	SWM通道DMA请求使能
* @details		指定DMA的请求源
* @param		none
* @return		none
* @note			none
*/
__STATIC_FORCEINLINE void swm_tx_dma_enable()
{
	__asm__ volatile("bseti %0,%0,%1":"+r"(DEV_PWM->IE):"i"(28));
}
#endif
