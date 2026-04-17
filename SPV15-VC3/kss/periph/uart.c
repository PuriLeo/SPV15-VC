/*
 * uart.c
 *
 *  Created on: 2023年5月29日
 *      Author: mglsq
 */
#include "kss.h"
#include "uart.h"

#include "../../common/board.h"

static void (*uart0_recv_callback)(uint8_t) = NULL;
static void (*uart1_recv_callback)(uint8_t) = NULL;

/**
* @brief      	根据通道号获取uart寄存器结构体指针
* @details		根据通道号获取uart寄存器结构体指针
* @param[in]	chx:uart通道，0~1
* @return		uart寄存器结构体指针
* @note
*/
__STATIC_FORCEINLINE DEV_UARTn_RegDef_f* _get_uart_handle(uint32_t chx)
{
	DEV_UARTn_RegDef_f *uart = NULL;
	if(chx == 0)
	{
		uart = DEV_UART0;
	}
	else if(chx == 1)
	{
		uart = DEV_UART1;
	}
	return uart;
}

/**
* @brief      	uart0中断处理函数
* @details		uart0中断处理函数
* @param[in]	none
* @return		none
* @note			none
*/
AS_ISR void uart0_irq_entry(void)
{
	nested_irq_enter();

	if(DEV_UART0->IE & DEV_UART0->PD & DEV_UARTn_PD_RX_FIFO_THR)
	{
		while(!DEV_UART0->STA_f.RX_FIFO_EMPTY)
		{
			uart0_recv_callback(DEV_UART0->RX_DAT);
		}
		DEV_UART0->PD = DEV_UARTn_PD_RX_FIFO_THR;
	}

	if(DEV_UART0->IE & DEV_UART0->PD & DEV_UARTn_PD_TIME_OUT)
	{
		while(!DEV_UART0->STA_f.RX_FIFO_EMPTY)
		{
			uart0_recv_callback(DEV_UART0->RX_DAT);
		}
		DEV_UART0->PD = DEV_UARTn_PD_TIME_OUT;
	}

	nested_irq_exit();
}

/**
* @brief      	uart1中断处理函数
* @details		uart1中断处理函数
* @param[in]	none
* @return		none
* @note			none
*/
AS_ISR void uart1_irq_entry(void)
{
	nested_irq_enter();

	if(DEV_UART1->IE & DEV_UART1->PD & DEV_UARTn_PD_RX_FIFO_THR)
	{
		while(!DEV_UART1->STA_f.RX_FIFO_EMPTY)
		{
			uart1_recv_callback(DEV_UART1->RX_DAT);
		}
		DEV_UART1->PD = DEV_UARTn_PD_RX_FIFO_THR;
	}

	if(DEV_UART1->IE & DEV_UART1->PD & DEV_UARTn_PD_TIME_OUT)
	{
		while(!DEV_UART1->STA_f.RX_FIFO_EMPTY)
		{
			uart1_recv_callback(DEV_UART1->RX_DAT);
		}
		DEV_UART1->PD = DEV_UARTn_PD_TIME_OUT;
	}

	nested_irq_exit();
}

/**
* @brief      	串口初始化
* @details		串口初始化
* @param[in]	chx:uart通道，0~1
* @param[in]	baud:串口波特率
* @return		none
* @note			如果recv_cb为NULL，串口采用查询式接收，否则采用中断+回调的方式接收数据
*/
void uart_init(uint32_t chx,uint32_t baud,void (*recv_cb)(uint8_t))
{
	DEV_UARTn_RegDef_f* uart = _get_uart_handle(chx);
	if(chx == 0)
	{
		#if __USE_UART0_PIN_CFG > 0
		uart_set_tx_pin(UART0_TX_PIN,UART0_TX_MFP);
		uart_set_rx_pin(UART0_RX_PIN,UART0_RX_MFP);
		#endif

		DEV_CMU->UARTnCLK_f[0].SEL = DEV_CMU_UARTnCLK_SEL_OSC_DEV;
		DEV_CMU->CLKEN0_f.UART0 = Enable;
		DEV_RMU->RSTEN0_f.UART0 = Enable;

		if(recv_cb != NULL)
		{
			uart0_recv_callback = recv_cb;

			uart->IE = DEV_UARTn_IE_RX_FIFO_THR | DEV_UARTn_IE_TIME_OUT;

			hwi_install(IRQ_Source_UART0, uart0_irq_entry, IRQ_Priority_1);
		}
	}
	else if(chx == 1)
	{
		#if __USE_UART1_PIN_CFG > 0
		uart_set_tx_pin(UART1_TX_PIN,UART1_TX_MFP);
		uart_set_rx_pin(UART1_RX_PIN,UART1_RX_MFP);
		#endif

		DEV_CMU->UARTnCLK_f[1].SEL = DEV_CMU_UARTnCLK_SEL_OSC_DEV;
		DEV_CMU->CLKEN0_f.UART1 = Enable;
		DEV_RMU->RSTEN0_f.UART1 = Enable;

		if(recv_cb != NULL)
		{
			uart1_recv_callback = recv_cb;

			uart->IE = DEV_UARTn_IE_RX_FIFO_THR | DEV_UARTn_IE_TIME_OUT;

			hwi_install(IRQ_Source_UART1, uart1_irq_entry, IRQ_Priority_1);
		}
	}

	uart->CFG =
			(8u << 20)	|	//Time Out
			(4u << 12)	|	//RX_FIFO_THR
			(4u << 8);	//TX_FIFO_THR


	uint32_t div = (((SoC_Runtime->Osc_Audio_Frequency << (7-1)) / baud + 64) >> 7) - 1;
	uart->DIV = div | (div << 16);

	uart->CTL = DEV_UARTn_CTL_RX_EN_ENABLE | DEV_UARTn_CTL_TX_EN_ENABLE;
}

/**
* @brief      	串口去初始化
* @details		串口去初始化
* @param[in]	chx:uart通道，0~1
* @return		none
* @note			none
*/
void uart_deinit(uint32_t chx)
{
	if(chx == 0)
	{
		DEV_CMU->CLKEN0_f.UART0 = Disable;
		DEV_RMU->RSTEN0_f.UART0 = Disable;

		#if __USE_UART0_PIN_CFG > 0
		DEV_GPIO->CTL[UART0_TX_PIN] = 0;
		DEV_GPIO->CTL[UART0_RX_PIN] = 0;
		#endif
	}
	else if(chx == 1)
	{
		DEV_CMU->CLKEN0_f.UART1 = Disable;
		DEV_RMU->RSTEN0_f.UART1 = Disable;

		#if __USE_UART1_PIN_CFG > 0
		DEV_GPIO->CTL[UART1_TX_PIN] = 0;
		DEV_GPIO->CTL[UART1_RX_PIN] = 0;
		#endif
	}
}

/**
* @brief      	串口写（发送）数据
* @details		串口写（发送）数据
* @param[in]	chx:uart通道，0~1
* @param[in]	buf:指向待写入的数据
* @param[in]	len:待写入数据的长度
* @return		none
* @note			阻塞式发送，直到数据发送完成
*/
void uart_write(uint32_t chx,uint8_t *buf,uint32_t len)
{
	DEV_UARTn_RegDef_f* uart = _get_uart_handle(chx);

	while(len--)
	{
		while(uart->STA_f.TX_FIFO_FULL);
		uart->TX_DAT = *buf++;
	}
	while(uart->STA_f.TX_BUSY);
}

/**
* @brief      	串口读（接收）数据
* @details		串口读（接收）数据
* @param[in]	chx:uart通道，0~1
* @param[in]	buf:指向容纳待读取数据的缓冲区
* @param[in]	len:待读取数据的长度
* @param[in]	timeout:读取超时时间，单位us
* @return		实际读取到数据量
* @note			阻塞式读取，直到指定长度的数据读取完成或者超时
*/
uint32_t uart_read(uint32_t chx,uint8_t *buf,uint32_t len,uint32_t timeout)
{
	DEV_UARTn_RegDef_f* uart = _get_uart_handle(chx);
	uint32_t read_len = 0;
	uint64_t end_time = brom_get_cycle() + timeout * (SoC_Runtime->Sysclk_Frequency / MHZ);

	while(read_len < len)
	{
		while(!uart->STA_f.RX_FIFO_EMPTY)
		{
			*buf++ = uart->RX_DAT;
			read_len++;
			if(read_len >= len)
			{
				break;
			}
		}
		if(brom_get_cycle() >= end_time)
		{
			break;
		}
	}
	return read_len;
}



