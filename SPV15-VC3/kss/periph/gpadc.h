/**
* @file  		gpadc.h
* @brief     	GPADC使用API
* @details
* @author      	Aamu
* @date        	2025-08-27 14:50
* @version     	V0.0
* @copyright    Copyright (c) 2017-2023  SpaceTouch Inc.
*/

#ifndef __PERIPH_GPADC_H__
#define __PERIPH_GPADC_H__

#include "platform.h"

typedef enum
{
	/*gpadc和touch信号不能同时选择*/
	//gpadc信号接口
	GPADC_Signal_None		= 0,
	GPADC_Signal_GPIO00 	= 1UL<<0,
	GPADC_Signal_GPIO01 	= 1UL<<1,
	GPADC_Signal_GPIO02 	= 1UL<<2,
	GPADC_Signal_GPIO03 	= 1UL<<3,
	GPADC_Signal_GPIO04 	= 1UL<<4,
	GPADC_Signal_GPIO05 	= 1UL<<5,
	GPADC_Signal_GPIO06 	= 1UL<<6,
	GPADC_Signal_GPIO07 	= 1UL<<7,
	GPADC_Signal_GPIO08 	= 1UL<<8,
	GPADC_Signal_VERF1P5 	= 1UL<<9,
	GPADC_Signal_GPIO22 	= 1UL<<10,
	GPADC_Signal_VBUS	 	= 1UL<<11,


	//touch信号接口
	TOUCH_Signal_None		= 0,
	TOUCH_Signal_GPIO00 	= 1UL<<16,
	TOUCH_Signal_GPIO01 	= 1UL<<17,
	TOUCH_Signal_GPIO02 	= 1UL<<18,
	TOUCH_Signal_GPIO03 	= 1UL<<19,
	TOUCH_Signal_GPIO04 	= 1UL<<20,
	TOUCH_Signal_GPIO05 	= 1UL<<21,
	TOUCH_Signal_GPIO06 	= 1UL<<22,
	TOUCH_Signal_GPIO07 	= 1UL<<23,
	TOUCH_Signal_GPIO08 	= 1UL<<24,
}gpadc_signal_source_t;

typedef enum
{
	GPADC_Mode_Single=0UL,		//单次采集
	GPADC_Mode_Circular=1UL,	//循环采集,需要timer配合
}gpadc_mode_t;

typedef struct
{
	uint32_t signal;			//信号输入， 值选择gpadc_signal_source_t
	uint32_t transfer_mode;		//采集模式方式，值选择gpadc_mode_t
	uint32_t time_ch;			//transfer_mode为连续模式时，使用的timer通道，值选择0或1
	uint32_t dma_en;			//dma获取数据使能,参数选择soc_set_t
	void (*irq_handle)();		//中断处理函数入口
	uint32_t touch_cycle;		//TOUCH 采样周期的选择 参数范围0-15
}gpadc_init_parameter_t;


/**
* @brief      	GPADC采集初始化
* @details		none
* @param		gpadc_init_param		：初始化参数：gpadc_init_parameter_t
* @return		none
* @note			none
*/

void gpadc_init(gpadc_init_parameter_t *gpadc_init_param);


/**
* @brief      	GPADC通道配置
* @details		none
* @param		signal_source	：gpadc_signal_source_t枚举，可以多个通道或
* @return		none
* @note			none
*/
void gpadc_config_channel(gpadc_signal_source_t signal_source);

/**
* @brief      	GPADC通道开始运行
* @details		none
* @param		none
* @return		none
* @note			none
*/
void gpadc_start(void);

/**
* @brief      	获取GPADC通道状态
* @details		none
* @param		none
* @return		0 ： 未采集
* 				1 ：正在采集
* @note			none
*/
uint32_t gpadc_get_state(void);

/**
* @brief      	获取GPADC通道采集数据
* @details		原始adc采样值，电压计算：
* 				通道0~9 ：  输入电压=GPADC_DAT/1024*3600(mV)
* 				通道10~11 ：输入电压=(GPADC_DAT*4)/1024*3600(mV)
* @param		none
* @return		原始adc采样值
* @note			none
*/
uint16_t gpadc_get_data(void);

/**
* @brief      	GPADC去初始化
* @details		none
* @param		none
* @return		none
* @note			none
*/
void gpadc_deinit(void);

/**
* @brief      	使能GPADC通道中断
* @details		none
* @param		none
* @return		none
* @note			none
*/
__STATIC_FORCEINLINE void gpadc_irq_enable(void)
{

	__asm__ volatile("bseti %0,%0,%1":"+r"(DEV_GPADC->IE):"i"(0UL));
}

/**
* @brief      	使能touch通道中断
* @details		none
* @param		none
* @return		none
* @note			none
*/
__STATIC_FORCEINLINE void touch_irq_enable(void)
{

	__asm__ volatile("bseti %0,%0,%1":"+r"(DEV_GPADC->IE):"i"(3UL));
}


/**
* @brief      	失能GPADC通道中断
* @details		none
* @param		none
* @return		none
* @note			none
*/
__STATIC_FORCEINLINE void gpadc_irq_disable(void)
{

	__asm__ volatile("bclri %0,%0,%1":"+r"(DEV_GPADC->IE):"i"(0UL));
}

/**
* @brief      	失能touch通道中断
* @details		none
* @param		none
* @return		none
* @note			none
*/
__STATIC_FORCEINLINE void touch_irq_disable(void)
{

	__asm__ volatile("bclri %0,%0,%1":"+r"(DEV_GPADC->IE):"i"(3UL));
}

/**
* @brief      	获取GPADC通道中断pending
* @details		none
* @param		none
* @return			-Reset 中断pending未产生，无有效数据
* 					-Set	中断pending产生，有有效数据
* @note			gpadc_start()后，有效数据产生后，将返回Set
*/
__STATIC_FORCEINLINE soc_set_t gpadc_irq_get_flag(void)
{

	soc_set_t flag;
	__asm__ volatile("bexti %0,%1,%2":"=r"(flag):"r"(DEV_GPADC->PD),"i"(0UL));
	return flag?Set:Reset;
}

/**
* @brief      	获取touch通道中断pending
* @details		none
* @param		none
* @return			-Reset 中断pending未产生，无有效数据
* 					-Set	中断pending产生，有有效数据
* @note			gpadc_start()后，有效数据产生后，将返回Set
*/
__STATIC_FORCEINLINE soc_set_t touch_irq_get_flag(void)
{

	soc_set_t flag;
	__asm__ volatile("bexti %0,%1,%2":"=r"(flag):"r"(DEV_GPADC->PD),"i"(3UL));
	return flag?Set:Reset;
}

/**
* @brief      	清除GPADC通道中断pending
* @details		none
* @param		none
* @return		none
* @note			调用gpadc_get_data()读取数据后，应调用改函数，以后续读数的正确性。
*/
__STATIC_FORCEINLINE void gpadc_irq_clear_flag(void)
{
	DEV_GPADC->PD = DEV_GPADC_PD_DAT_END_PD;
}

/**
* @brief      	清除touch通道中断pending
* @details		none
* @param		none
* @return		none
* @note			调用gpadc_get_data()读取数据后，应调用改函数，以后续读数的正确性。
*/
__STATIC_FORCEINLINE void touch_irq_clear_flag(void)
{
	DEV_GPADC->PD = DEV_GPADC_PD_TOUCH_PD;
}

void gpadc_irq_init(eclic_irq_priority_t IRQ_Priority_x);



/**************应用********************/
/**
* @brief      	GPADC采集初始化
* @details		配置gpadc和touch
* @param		signal		采集的信号接口，可以多个端口逻辑或，选值，gpadc_signal_source_t
* 				touch_cycle touch信号采集的cycle
* @return		0 :成功
* 				-1：失败
* @note			none
*/
int32_t gpadc_touch_init(uint32_t touch_cycle);
int32_t adc_touch_init(gpadc_signal_source_t signal);
int32_t adc_touch_deint();
int32_t adc_gpadc_init(gpadc_signal_source_t signal);
int32_t adc_gpadc_deint();

/**
* @brief      	GPADC采集开始
* @details		对gpadc_touch_init()的参数signal经行一轮采集
* @param		none
* @return		0 :成功
* 				-1：失败
* @note			none
*/
int32_t gpadc_touch_start();

/**
* @brief      	获取GPADC_Signal_GPIOXX接口的数据
* @details		none
* @param		value ：uint16_t *类型指针，存放gpadc数据的数组首地址，长度至少为配置gpadc端口的个数
* 				cnt 长度为配置gpadc端口的个数
* @return		读取接口数据的数量
* @note			!!!返回16bit数据
*/
int32_t gpadc_get_value(uint16_t *value,int cnt);

/**
* @brief      	获取TOUCH_Signal_GPIOXX接口的数据
* @details		none
* @param		value ：uint32_t *类型指针，存放touch数据的数组首地址，长度至少为配置touch端口的个数
* 				cnt 长度为配置touch端口的个数
* @return		读取接口数据的数量
* @note			！！！返回32bit数据
*/
int32_t touch_get_value(uint32_t *value,int cnt);

#endif
