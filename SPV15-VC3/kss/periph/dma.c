/**
* @file  		dma.c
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

#include "dma.h"
#include "hwi.h"


typedef struct
{
	void (*half_irq_handle)();		//半完成中断处理句柄，为NULL表示不使能中断处理，
	void (*transfer_irq_handle)();	//搬运完成中断处理句柄，为NULL表示不使能中断处理
}dma_ch_irq_handle_t;

dma_ch_irq_handle_t dma_ch_irq_handle[DMA_CH_MAX]={0};//dma存在三个通道

typedef enum
{
	DMA_Device_Sel_None=0UL,
	DMA_Device_Sel_SPI0_TX=0UL,
	DMA_Device_Sel_SPI0_RX=0UL,
	DMA_Device_Sel_UART0_TX=1UL,
	DMA_Device_Sel_UART0_RX=1UL,
	DMA_Device_Sel_UART1_TX=2UL,
	DMA_Device_Sel_UART1_RX=2UL,
	DMA_Device_Sel_DSM_TX=3UL,
	DMA_Device_Sel_CAP0_RX=3UL,
	DMA_Device_Sel_CAP1_RX=4UL,
	DMA_Device_Sel_SPI1_TX=5UL,
	DMA_Device_Sel_SPI1_RX=5UL,
	DMA_Device_Sel_PWM_TX=6UL,
	DMA_Device_Sel_ADC_RX=6UL,

}dma_device_sel_t;



typedef enum
{
	DMA_Address_Slave_Memory=0UL,
	DMA_Address_Slave_Device=1UL,
}dma_addr_slave_t;


typedef enum
{
	DMA_SPI0_TX_ADDR = (uint32_t)&DEV_SPI0->TX_DAT,
	DMA_SPI0_RX_ADDR = (uint32_t)&DEV_SPI0->RX_DAT,

	DMA_UART0_TX_ADDR = (uint32_t)&DEV_UART0->TX_DAT,
	DMA_UART0_RX_ADDR = (uint32_t)&DEV_UART0->RX_DAT,

	DMA_UART1_TX_ADDR = (uint32_t)&DEV_UART1->TX_DAT,
	DMA_UART1_RX_ADDR = (uint32_t)&DEV_UART1->RX_DAT,

	DMA_DSM_TX_ADDR = (uint32_t)&DEV_DSM->WFIFO,
	DMA_CAP0_RX_ADDR = (uint32_t)&DEV_TIMER->TIMER[0].CAP,

	DMA_CAP1_RX_ADDR = (uint32_t)&DEV_TIMER->TIMER[1].CAP,

	DMA_SPI1_TX_ADDR = (uint32_t)&DEV_SPI1->TX_DAT,
	DMA_SPI1_RX_ADDR = (uint32_t)&DEV_SPI1->RX_DAT,

	DMA_PWM_TX_ADDR = (uint32_t)&DEV_PWM->PWM0_TX_DAT,
	DMA_ADC_RX_ADDR = (uint32_t)&DEV_GPADC->DAT,
}dma_peripheral_addr_t;
#define DMA_PERIPHERAL_ADDR_TABLE_LEN 8UL

/**
* @brief      	根据地址获取DMA device interface select 值
* @details		根据地址判断是否为外设fifo地址。根据地址获取ifs
* @param		addr: 空间地址
* @return		none
* @note			不对外调用
*/
static int32_t dma_set_ifs(uint32_t addr)
{
	int32_t i=7;
	if((addr == DMA_SPI0_TX_ADDR)
	||(addr == DMA_SPI0_RX_ADDR))
	{
		i=0;
	}
	else if((addr == DMA_UART0_TX_ADDR)
	||(addr == DMA_UART0_RX_ADDR))
	{
		i=1;
	}
	else if((addr == DMA_UART1_TX_ADDR)
	||(addr == DMA_UART1_RX_ADDR))
	{
		i=2;
	}
	else if((addr == DMA_DSM_TX_ADDR)
	||(addr == DMA_CAP0_RX_ADDR))
	{
		i=3;
	}
	else if((addr == DMA_CAP1_RX_ADDR))
	{
		i=4;
	}
	else if((addr == DMA_SPI1_TX_ADDR)
	||(addr == DMA_SPI1_RX_ADDR))
	{
		i=5;
	}
	else if((addr == DMA_PWM_TX_ADDR)
	||(addr == DMA_ADC_RX_ADDR))
	{
		i=6;
	}
	return i;
}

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
void dma_init(uint32_t chx,dma_init_parameter_t *dma_init_param)
{
	DEV_CMU->CLKEN0_f.DMA = 1UL;
	DEV_RMU->RSTEN0_f.DMA = 1UL;

	uint32_t src_addr,dst_addr;
	uint32_t src_ifs,dst_ifs;
	uint32_t src_type,dst_type;
	uint32_t src_slave,dst_slave;
	uint32_t slot_offset;
	uint32_t half_flag=0UL; //1:可以有half pending
	uint32_t data_length;


	data_length = dma_init_param->data_width;
	data_length = data_length*dma_init_param->data_length;

	__asm__ volatile("ctz %0,%1\n\t"
					 "addi %0,%0,-6\n\t"
					 "sgtz %0,%0"
					 :"+&r"(half_flag)
					 :"r"(data_length));
	slot_offset = data_length>>half_flag;
	slot_offset = (slot_offset+63UL)>>6;

	src_addr = dma_init_param->src_addr;
	dst_addr = dma_init_param->dst_addr;
	src_ifs = dma_set_ifs(src_addr);
	dst_ifs = dma_set_ifs(dst_addr);

	src_slave=DMA_Address_Slave_Device;
	src_type = DMA_Address_Type_Fix;
	if(src_ifs==(DMA_PERIPHERAL_ADDR_TABLE_LEN-1UL))
	{
		src_slave=DMA_Address_Slave_Memory;
		src_ifs = DMA_Device_Sel_None;
		src_type = dma_init_param->src_dir;

	}
	dst_slave=DMA_Address_Slave_Device;
	dst_type = DMA_Address_Type_Fix;
	if(dst_ifs==(DMA_PERIPHERAL_ADDR_TABLE_LEN-1UL))
	{
		dst_slave=DMA_Address_Slave_Memory;
		dst_ifs = DMA_Device_Sel_None;

		dst_type = dma_init_param->dst_dir;
	}

	DEV_DMA->CHN[chx].SSA = src_addr;///<源地址
	DEV_DMA->CHN[chx].SOA = (slot_offset-1)<<22; ///<源数据存储形式中每个槽之间（头到头）的间距偏移 64的倍数


	DEV_DMA->CHN[chx].DSA = dst_addr;///<目的地址
	DEV_DMA->CHN[chx].DOA = (slot_offset-1)<<22;///<目的数据存储形式中每个槽之间（头到头）的间距偏移 64的倍数


	DEV_DMA->CHN[chx].CFG = ((dma_init_param->data_width-1UL)<<10)///<源数据搬运宽度
							|(src_ifs<<4)///<源地址选择，需要与src_start_addr相符合
							|src_type<<1///<源地址增长方式
							|src_slave///<源数据存放的存储位置（memory或外设）
							|dma_init_param->transfer_mode<<15///<重载使能
							|chx<<12///<优先级
							|(dst_ifs<<20)///<目的地址选择，需要与src_start_addr相符合
							|dst_type<<17///<目的地址增长方式
							|dst_slave<<16;///<目的数据存放的存储位置（memory或外设）

	DEV_DMA->CHN[chx].LEN =  DEV_DMA_CHNn_LEN_SLOT_NUM(1+half_flag) ///<搬运总数据存储形式槽的数量，1-0x10
							|DEV_DMA_CHNn_LEN_BYTE_NUM(data_length>>half_flag) ;///<数据总数据存储形式槽中的数据数量，1-0x10000

	dma_ch_irq_handle[chx].half_irq_handle = dma_init_param->half_irq_handle;
	if(dma_init_param->half_irq_handle!=NULL)
	{
		dma_irq_enable(chx,DMA_Half_Transfer_IT);
	}
	else
	{
		dma_irq_disbale(chx,DMA_Half_Transfer_IT);
	}

	dma_ch_irq_handle[chx].transfer_irq_handle = dma_init_param->transfer_irq_handle;
	if(dma_init_param->transfer_irq_handle!=NULL)
	{
		dma_irq_enable(chx,DMA_Transfer_IT);
	}
	else
	{
		dma_irq_disbale(chx,DMA_Transfer_IT);
	}
}

AS_DRIVER
void dma_regist_irq(uint32_t ch,dma_it_type_t it_type,void (*irq_handle)())
{

	if(it_type==DMA_Transfer_IT)
	{
		dma_ch_irq_handle[ch].transfer_irq_handle = irq_handle;
	}
	else if(it_type==DMA_Half_Transfer_IT)
	{
		dma_ch_irq_handle[ch].half_irq_handle = irq_handle;
	}

}

/**
* @brief      	DMA通道去初始化
* @details		None
* @param		chx			  ：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* @return		none
* @note			调用该函数后，DMA通道状态进入复位态DMA_State_Reset
*/
AS_DRIVER
void dma_deinit(uint32_t chx)
{
	DEV_DMA->EN = 1UL<<(chx+16);
	DEV_DMA->IE &= ~((0x10101UL)<<chx);
	DEV_DMA->PD = (0x10101UL)<<chx;

	DEV_DMA->CHN[chx].SSA = Reset;
	DEV_DMA->CHN[chx].SOA = Reset;
	DEV_DMA->CHN[chx].DSA = Reset;
	DEV_DMA->CHN[chx].DOA = Reset;
	DEV_DMA->CHN[chx].CFG = Reset;
	DEV_DMA->CHN[chx].LEN = Reset;


}

/**
* @brief      	获取DMA通道状态
* @details		none
* @param		chx	：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* @return		DMA通道当前状态，值范围dma_state_t
* @note			DMA_State_Inited时，可调用dma_start(),dma_deinit()，无效调用dma_init(),dma_abort(),dma_pause(),dma_resume();
* 				DMA_State_Reset时，可调用dma_init()，不可调用dma_start()，无效调用dma_deinit()，dma_abort(),dma_pause(),dma_resume();
* 				DMA_State_Running时，可调用dma_abort(),dma_pause()，不可调用dma_init(),dma_deinit()函数，无效调用dma_start(),dma_resume();
* 				DMA_State_Paused时，可调用dma_resume()，不可调用dma_init(),dma_deinit(),dma_abort()函数，无效调用dma_pause(),dma_start();
*/
dma_state_t dma_get_state(uint32_t chx)
{
	dma_state_t state = DMA_State_Inited;
	if(DEV_DMA->CHN[chx].CFG_f.PAUSE != Reset)
	{
		state = DMA_State_Paused;
	}
	else if((DEV_DMA->EN & (1UL<<chx)) != Reset)
	{
		state = DMA_State_Running;
	}
	else if((DEV_DMA->CHN[chx].SSA == Reset) ||
	(DEV_DMA->CHN[chx].SOA == Reset) ||
	(DEV_DMA->CHN[chx].DSA == Reset) ||
	(DEV_DMA->CHN[chx].DOA == Reset) ||
	(DEV_DMA->CHN[chx].CFG == Reset) ||
	(DEV_DMA->CHN[chx].LEN == Reset))
	{
		state = DMA_State_Reset;
	}
	else
	{
		state = DMA_State_Inited;
	}

	return state;
}


/**
* @brief      	获取DMA通道搬运剩余量
* @details		none
* @param		chx	：DMA通道号 参数范围0-(DMA_CH_MAX-1)
* @return		DMA通道当前搬运剩余量 单位byte
* @note			返回值不是任何时候都有效，只有当DMA通道处于DMA_State_Running或DMA_State_Paused状态，返回值有效
*/
uint32_t dma_get_transfer_residual(uint32_t chx)
{
	uint32_t byte_number = DEV_DMA->CHN[chx].LEN_f.BYTE_NUM;

	uint32_t residue = DEV_DMA->CHN[chx].STA;
	uint32_t residue_slot = ((residue>>16)+0UL)&0xffff;
	uint32_t residue_byte = (residue&0xffff)+1UL;

	return (byte_number*residue_slot)+residue_byte;
}


__attribute__((interrupt,aligned(4)))
void dma_handle_entry()
{
	nested_irq_enter();

	for(int i=0;i<DMA_CH_MAX;i++)
	{
		if(dma_irq_get_enable(i,DMA_Half_Transfer_IT)==Set)///<中断是否打开
		{
			if(dma_ch_irq_handle[i].half_irq_handle!=NULL)///<是否注册中断服务函数
			{
				dma_ch_irq_handle[i].half_irq_handle();
			}
		}
		if(dma_irq_get_enable(i,DMA_Transfer_IT)==Set)///<中断是否打开
		{
			if(dma_ch_irq_handle[i].transfer_irq_handle!=NULL)///<是否注册中断服务函数
			{
				dma_ch_irq_handle[i].transfer_irq_handle();
			}
		}
	}

	nested_irq_exit();
}
AS_DRIVER
void dma_irq_init()
{
	hwi_install(IRQ_Source_DMA, (void (*)())dma_handle_entry, IRQ_Priority_1);

}
