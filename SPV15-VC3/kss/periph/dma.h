/**
* @file  		dma.h
* @brief     	提供dma使用接口,对连续空间数据经行搬运
* @details		初始化
* 				中断管理：指定长度的半完成中断和完成中断
* 				运行状态管理
* @author      	Aamu
* @date        	2023-05-29 16:23
* @version     	V0.0
* @copyright    Copyright (c) 2017-2023  SpaceTouch Inc.
*
* +v0.0
* 	dma api 建立
*
*/
#ifndef __PERIPH_DMA_H__
#define __PERIPH_DMA_H__

#include "platform.h"

#define DMA_CH_MAX 3

typedef enum
{

	DMA_Half_Transfer_IT = 8UL,		//半完成中断
	DMA_Transfer_IT = 0UL			//完成中断

}dma_it_type_t;

typedef enum
{
	DMA_Data_Width_8Bit=1UL,	//搬运单位为byte
	DMA_Data_Width_16Bit=2UL,	//搬运单位为short
	DMA_Data_Width_32Bit=4UL	//搬运单位为word
}dma_data_width_t;

typedef enum
{
	DMA_Mode_Single=0UL,	//单次搬运
	DMA_Mode_Circular=1UL,	//循环搬运
}dma_mode_t;


typedef enum
{
	DMA_Address_Type_Fix=0UL,
	DMA_Address_Type_Inc=1UL,
}dma_addr_type_t;


typedef struct
{
	uint32_t src_addr;				//源空间首地址
	uint32_t dst_addr;				//目的空间首地址
	uint32_t data_width;			//搬运单位数据宽度 值选择dma_data_width_t或用sizeof()指定
	uint32_t data_length;			//总搬运长度 单位data_width 参数范围1-10240
	uint32_t transfer_mode; 		//搬运模式 值选择dma_mode_t
	uint32_t src_dir; 				//源地址空间增长方式，mem空间有效，值选择dma_addr_type_t
	uint32_t dst_dir; 				//源地址空间增长方式，mem空间有效，值选择dma_addr_type_t

	//!!!note 当搬运总量（byte）不是64byte的偶数倍，不存在半完成中断，强行使能半完成中断，会和完成中断一起到达
	void (*half_irq_handle)();		//半完成中断处理句柄，为NULL表示不使能中断处理，
	void (*transfer_irq_handle)();	//搬运完成中断处理句柄，为NULL表示不使能中断处理
}dma_init_parameter_t;


typedef enum
{
	DMA_State_Inited = 0UL,		//初始状态，dma_init() 或 dma_abort()函数进入该状态
	DMA_State_Reset = 1UL,	//复位状态，dma_deinit()函数进入该状态
	DMA_State_Running = 2UL,	//搬运状态，dma_start() 或 dma_resume()函数进入该状态
	DMA_State_Paused = 3UL,		//搬运暂停状态，dma_pause()函数进入该状态
}dma_state_t;

/**
* @brief      	DMA通道初始化
* @details		根据dma_init_parameter_t 参数初始化通道
* @param		chx			  ：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* 				dma_init_param：dma_init_parameter_t结构体指针
* @return		none
* @note			当搬运总量（byte）不是64byte的偶数倍，不存在半完成中断，强行使能半完成中断，会和完成中断一起到达。
* @note			调用该函数后，DMA通道状态进入初始态DMA_State_Inited
*/
AS_DRIVER
void dma_init(uint32_t chx,dma_init_parameter_t *dma_init_param);

AS_DRIVER
void dma_regist_irq(uint32_t ch,dma_it_type_t it_type,void (*irq_handle)());

/**
* @brief      	DMA通道去初始化
* @details		None
* @param		chx			  ：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* @return		none
* @note			调用该函数后，DMA通道状态进入复位态DMA_State_Reset
*/
AS_DRIVER
void dma_deinit(uint32_t chx);

/**
* @brief      	DMA通道开始搬运
* @details		None
* @param		chx			  ：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* @return		none
* @note			dma_init()后调用该函数，开始搬运
* @note			调用该函数后，DMA通道状态进入搬运状态DMA_State_Running
* @note			若搬运模式是DMA_Mode_Single，在数据搬运完成后，状态会自动回到初始态DMA_State_Inited
*/
__STATIC_FORCEINLINE void dma_start(uint32_t chx)
{
	DEV_DMA->EN = (1UL<<chx)| (1UL<<(chx+16));
}

/**
* @brief      	终止DMA通道搬运
* @details		None
* @param		chx			  ：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* @return		none
* @note			dma_start()后调用该函数，终止搬运
* @note			调用该函数后，DMA通道状态进入初始状态DMA_State_Inited
*/
__STATIC_FORCEINLINE void dma_abort(uint32_t chx)
{
	DEV_DMA->EN = 1UL<<(chx+16);

	if (__builtin_constant_p(chx))
	{
		__asm__ volatile("bclri %0,%0,%1":"+r"(DEV_DMA->CHN[chx].CFG):"i"(28UL));
	}
	else
	{
		__asm__ volatile("bclri %0,%0,%1":"+r"(DEV_DMA->CHN[chx].CFG):"i"(28UL));
	}
}
/**
* @brief      	暂停DMA通道搬运
* @details		None
* @param		chx			  ：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* @return		none
* @note			dma_start()后调用该函数，暂停搬运
* @note			调用该函数后，DMA通道状态进入暂停状态DMA_State_Paused
*/
__STATIC_FORCEINLINE void dma_pause(uint32_t chx)
{
	__asm__ volatile("bseti %0,%0,%1":"+r"(DEV_DMA->CHN[chx].CFG):"i"(28UL));
}

/**
* @brief      	恢复暂停的DMA通道搬运
* @details		None
* @param		chx			  ：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* @return		none
* @note			dma_pause()后调用该函数，恢复搬运
* @note			调用该函数后，DMA通道状态进入搬运状态DMA_State_Running
*/
__STATIC_FORCEINLINE void dma_resume(uint32_t chx)
{
	__asm__ volatile("bclri %0,%0,%1":"+r"(DEV_DMA->CHN[chx].CFG):"i"(28UL));
}

/**
* @brief      	获取DMA通道状态
* @details		none
* @param		chx	：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* @return		DMA通道当前状态，值范围dma_state_t
* @note			DMA_State_Inited时，可调用dma_start(),dma_deinit()，无效调用dma_init(),dma_abort(),dma_pause(),dma_resume();
* 				DMA_State_Reset时，可调用dma_init()，不可调用dma_start()，无效调用dma_deinit()，dma_abort(),dma_pause(),dma_resume();
* 				DMA_State_Running时，可调用dma_abort(),dma_pause()，不可调用dma_init(),dma_deinit()函数，无效调用dma_start(),dma_resume();
* 				DMA_State_Paused时，可调用dma_resume(),dma_abort()，不可调用dma_init(),dma_deinit()函数，无效调用dma_pause(),dma_start();
*/
dma_state_t dma_get_state(uint32_t chx);

/**
* @brief      	获取DMA通道搬运剩余量
* @details		none
* @param		chx	：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* @return		DMA通道当前搬运剩余量 单位byte
* @note			返回值不是任何时候都有效，只有当DMA通道处于DMA_State_Running或DMA_State_Paused状态，返回值有效
*/
uint32_t dma_get_transfer_residual(uint32_t chx);

/**
* @brief      	使能DMA通道中断
* @details		使能DMA中断服务函数能够进入，不影响DMA中断pending的产生
* @param		chx		：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* 				it_type ：中断类型，选择dma_it_type_t
* 						- DMA_Half_Transfer_IT  半完成中断
*						- DMA_Transfer_IT		 完成中断
* @return		none
* @note			当搬运总量（byte）不是64byte的偶数倍，不存在半完成中断，强行使能半完成中断，会和完成中断一起到达
*/
__STATIC_FORCEINLINE void dma_irq_enable(uint32_t chx,dma_it_type_t it_type)
{
	if (__builtin_constant_p(chx) && __builtin_constant_p(it_type))
	{
		__asm__ volatile("bseti %0,%0,%1":"+r"(DEV_DMA->IE):"i"(chx+it_type));
	}
	else
	{
		__asm__ volatile("bset %0,%0,%1":"+r"(DEV_DMA->IE):"r"(chx+it_type));
	}
}

/**
* @brief      	失能DMA通道中断
* @details		失能DMA中断服务函数不能进入，不影响DMA中断pending的产生
* @param		chx		：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* 				it_type ：中断类型，选择dma_it_type_t
* 						- DMA_Half_Transfer_IT  半完成中断
*						- DMA_Transfer_IT		 完成中断
* @return		none
* @note			当搬运总量（byte）不是64byte的偶数倍，不存在半完成中断，强行使能半完成中断，会和完成中断一起到达
*/
__STATIC_FORCEINLINE void dma_irq_disbale(uint32_t chx,dma_it_type_t it_type)
{
	if (__builtin_constant_p(chx) && __builtin_constant_p(it_type))
	{
		__asm__ volatile("bclri %0,%0,%1":"+r"(DEV_DMA->IE):"i"(chx+it_type));
	}
	else
	{
		__asm__ volatile("bclr %0,%0,%1":"+r"(DEV_DMA->IE):"r"(chx+it_type));
	}
}

/**
* @brief      	获取DMA通道中断使能
* @details
* @param		chx		：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* 				it_type ：中断类型，选择dma_it_type_t
* 						- DMA_Half_Transfer_IT  半完成中断
*						- DMA_Transfer_IT		 完成中断
* @return		- Set	对应中断已经使能
* 				- Reset 对应中断未使能
* @note			当搬运总量（byte）不是64byte的偶数倍，不存在半完成中断，强行使能半完成中断，会和完成中断一起到达
*/
__STATIC_FORCEINLINE soc_set_t dma_irq_get_enable(uint32_t chx,dma_it_type_t it_type)
{
	register uint32_t __irq_enable=0;
	if (__builtin_constant_p(chx) && __builtin_constant_p(it_type))
	{
		__asm__ volatile("bexti %0,%1,%2":"=r"(__irq_enable):"r"(DEV_DMA->IE),"i"(chx+it_type));
	}
	else
	{
		__asm__ volatile("bext %0,%1,%2":"=r"(__irq_enable):"r"(DEV_DMA->IE),"r"(chx+it_type));
	}

	return __irq_enable?Set:Reset;
}

/**
* @brief      	获取DMA通道中断pending标志
* @details		当搬运量达到设定值，即产生中断pending，pending的产生不受中断使能或失能影响
* @param		chx		：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* 				it_type ：中断类型，选择dma_it_type_t
* 						- DMA_Half_Transfer_IT  半完成中断
*						- DMA_Transfer_IT		 完成中断
* @return		- Set	对应中断pending置位
* 				- Reset 对应中断pending复位
* @note			当搬运总量（byte）不是64byte的偶数倍，不存在半完成中断，强行使能半完成中断，会和完成中断一起到达
*/
__STATIC_FORCEINLINE soc_set_t dma_irq_get_flag(uint32_t chx,dma_it_type_t it_type)
{
	register uint32_t __irq_flag=0;
	if (__builtin_constant_p(chx) && __builtin_constant_p(it_type))
	{
		__asm__ volatile("bexti %0,%1,%2":"=r"(__irq_flag):"r"(DEV_DMA->PD),"i"(chx+it_type));
	}
	else
	{
		__asm__ volatile("bext %0,%1,%2":"=r"(__irq_flag):"r"(DEV_DMA->PD),"r"(chx+it_type));
	}

	return __irq_flag?Set:Reset;
}

/**
* @brief      	清除DMA通道中断pending标志
* @details		none
* @param		chx		：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* 				it_type ：中断类型，选择dma_it_type_t
* 						- DMA_Half_Transfer_IT  半完成中断
*						- DMA_Transfer_IT		 完成中断
* @return		none
* @note			当搬运总量（byte）不是64byte的偶数倍，不存在半完成中断，强行使能半完成中断，会和完成中断一起到达
*/
__STATIC_FORCEINLINE void dma_irq_clear_flag(uint32_t chx,dma_it_type_t it_type)
{
	DEV_DMA->PD = (1<<(it_type+chx));
}

AS_DRIVER
void dma_irq_init();

#endif
