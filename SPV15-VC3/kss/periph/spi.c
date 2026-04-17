/*
 * spi.c
 *
 *  Created on: 2023年6月1日
 *      Author: mglsq
 */
#include "spi.h"

#include "../../common/board.h"

/**
* @brief      	根据通道号获取spi寄存器结构体指针
* @details		根据通道号获取spi寄存器结构体指针
* @param[in]	chx:spi通道，0~1
* @return		spi寄存器结构体指针
* @note
*/
__STATIC_FORCEINLINE DEV_SPIn_RegDef_f* _get_spi_handle(uint32_t chx)
{
	DEV_SPIn_RegDef_f *spi = NULL;
	if(chx == 0)
	{
		spi = DEV_SPI0;
	}
	else if(chx == 1)
	{
		spi = DEV_SPI1;
	}
	return spi;
}

/**
* @brief      	spi初始化
* @details		spi初始化
* @param[in]	chx:spi通道，0~1
* @param[in]	baud:spi波特率
* @return		none
* @note			spi使用OSC_AUDIO时钟，波特率分频范围为1~256
*/
void spi_init(uint32_t chx,uint32_t baud)
{
	DEV_SPIn_RegDef_f *spi = _get_spi_handle(chx);

	if(baud > SoC_Runtime->Osc_Audio_Frequency)
	{
		baud = SoC_Runtime->Osc_Audio_Frequency;
	}
	else if(baud < (SoC_Runtime->Osc_Audio_Frequency / 256))
	{
		baud = SoC_Runtime->Osc_Audio_Frequency / 256;
	}
	uint32_t div = SoC_Runtime->Osc_Audio_Frequency / baud;

	if(chx == 0)
	{
		#if __USE_SPI0_PIN_CFG > 0
		DEV_GPIO->CTL[SPI0_NSS_PIN] = SPI0_NSS_MFP;
		DEV_GPIO->CTL[SPI0_SCK_PIN] = SPI0_SCK_MFP;
		DEV_GPIO->CTL[SPI0_MOSI_PIN] = SPI0_MOSI_MFP;
		DEV_GPIO->CTL[SPI0_MISO_PIN] = SPI0_MISO_MFP|DEV_GPIO_CTL_PU_ENABLE;
		#endif

		DEV_CMU->SPInCLK[0] = ((div - 1) << 4) | DEV_CMU_SPInCLK_SEL_OSC_AUDIO;
		DEV_CMU->CLKEN0_f.SPI0 = Enable;
		DEV_RMU->RSTEN0_f.SPI0 = Enable;
	}
	else if(chx == 1)
	{
		#if __USE_SPI1_PIN_CFG > 0
		DEV_GPIO->CTL[SPI1_NSS_PIN] = SPI1_NSS_MFP;
		DEV_GPIO->CTL[SPI1_SCK_PIN] = SPI1_SCK_MFP;
		DEV_GPIO->CTL[SPI1_MOSI_PIN] = SPI1_MOSI_MFP;
		DEV_GPIO->CTL[SPI1_MISO_PIN] = SPI1_MISO_MFP|DEV_GPIO_CTL_PU_ENABLE;
		#endif

		DEV_CMU->SPInCLK[1] = ((div - 1) << 4) | DEV_CMU_SPInCLK_SEL_OSC_AUDIO;
		DEV_CMU->CLKEN0_f.SPI1 = Enable;
		DEV_RMU->RSTEN0_f.SPI1 = Enable;
	}

	spi->CTL =
			DEV_SPIn_CTL_SPI_RX_EN_ENABLE	|
			DEV_SPIn_CTL_SPI_TX_EN_ENABLE	|
			DEV_SPIn_CTL_SPI_EN_ENABLE;

	uint64_t t_end = brom_get_cycle() + (baud / MHZ + 1) * (SoC_Runtime->Sysclk_Frequency/MHZ);
	while(brom_get_cycle() < t_end);
}

/**
* @brief      	spi去初始化
* @details		spi去初始化
* @param[in]	chx:spi通道，0~1
* @return		none
* @note			none
*/
void spi_deinit(uint32_t chx)
{
	if(chx == 0)
	{
		DEV_CMU->CLKEN0_f.SPI0 = Disable;
		DEV_RMU->RSTEN0_f.SPI0 = Disable;

		#if __USE_SPI0_PIN_CFG > 0
		DEV_GPIO->CTL[SPI0_NSS_PIN] = 0;
		DEV_GPIO->CTL[SPI0_SCK_PIN] = 0;
		DEV_GPIO->CTL[SPI0_MOSI_PIN] = 0;
		DEV_GPIO->CTL[SPI0_MISO_PIN] = 0;
		#endif
	}
	else if(chx == 1)
	{
		DEV_CMU->CLKEN0_f.SPI1 = Disable;
		DEV_RMU->RSTEN0_f.SPI1 = Disable;

		#if __USE_SPI1_PIN_CFG > 0
		DEV_GPIO->CTL[SPI1_NSS_PIN] = 0;
		DEV_GPIO->CTL[SPI1_SCK_PIN] = 0;
		DEV_GPIO->CTL[SPI1_MOSI_PIN] = 0;
		DEV_GPIO->CTL[SPI1_MISO_PIN] = 0;
		#endif
	}
}

/**
* @brief      	spi 复位RX FIFO
* @details		spi 复位RX FIFO
* @param[in]	spi:spi通道，0~1
* @return		none
* @note			RX FIFO中的数据将被清空
*/
void spi_reset_rx_fifo(uint32_t chx)
{
	DEV_SPIn_RegDef_f *spi = _get_spi_handle(chx);
	spi->CTL_f.RX_FIFO_RST = 1;
	spi->CTL_f.RX_FIFO_RST = 0;
}

/**
* @brief      	spi 复位TX FIFO
* @details		spi 复位TX FIFO
* @param[in]	spi:spi通道，0~1
* @return		none
* @note			TX FIFO中的数据将被清空
*/
void spi_reset_tx_fifo(uint32_t chx)
{
	DEV_SPIn_RegDef_f *spi = _get_spi_handle(chx);
	spi->CTL_f.TX_FIFO_RST = 1;
	spi->CTL_f.TX_FIFO_RST = 0;
}


/**
* @brief      	spi NSS信号控制
* @details		spi NSS信号控制
* @param[in]	spi:spi通道，0~1
* @param[in]	en:Enable,NSS有效（低电平）；Disable，NSS无效（高电平）
* @return		none
* @note			none
*/
void spi_nss_ctrl(uint32_t chx,soc_enable_t en)
{
	DEV_SPIn_RegDef_f *spi = _get_spi_handle(chx);
	spi->CTL_f.SPI_CS = en;
}

/**
* @brief      	spi传输1个字节
* @details		spi传输1个字节
* @param[in]	chx:spi通道，0~1
* @param[in]	dat:要发送的数据
* @return		接收到的数据
* @note			none
*/
uint8_t spi_transfer(uint32_t chx,uint8_t dat)
{
	DEV_SPIn_RegDef_f *spi = _get_spi_handle(chx);
	spi->CTL_f.RX_FIFO_RST = 1;
	spi->CTL_f.RX_FIFO_RST = 0;
	spi->TX_DAT = dat;
	while(spi->STA_f.RX_EMPTY);
	return (uint8_t)spi->RX_DAT;
}

/**
* @brief      	spi批量传输
* @details		spi批量传输
* @param[in]	chx:spi通道，0~1
* @param[in]	out:指向要发送的数据
* @param[in]	in:指向容纳接收数据的缓冲区
* @param[in]	len:数据长度
* @return		none
* @note			none
*/
void spi_bulk_transfer(uint32_t chx,uint8_t *out,uint8_t *in,uint32_t len)
{
	DEV_SPIn_RegDef_f *spi = _get_spi_handle(chx);

	uint32_t tx_len = len;
	while(len)
	{
		if((tx_len > 0) && (!spi->STA_f.TX_FULL))
		{
			spi->TX_DAT = *out++;
			tx_len--;
		}
		if(!spi->STA_f.RX_EMPTY)
		{
			*in++ = spi->RX_DAT;
			len--;
		}
	}
}

/**
* @brief      	spi批量写数据
* @details		spi批量写数据
* @param[in]	chx:spi通道，0~1
* @param[in]	buf:指向要发送的数据
* @param[in]	len:数据长度
* @return		none
* @note			阻塞式，单工发送
*/
void spi_bulk_write(uint32_t chx,uint8_t *buf,uint32_t len)
{
	DEV_SPIn_RegDef_f *spi = _get_spi_handle(chx);

	spi->CTL_f.SPI_RX_EN = Disable;
	while(len--)
	{
		while(spi->STA_f.TX_FULL);
		spi->TX_DAT = *buf++;
	}
	while(!spi->STA_f.TX_EMPTY);
	while(!spi->STA_f.SPI_IDLE);
	spi->CTL_f.SPI_RX_EN = Enable;
}

/**
* @brief      	spi批量读数据
* @details		spi批量读数据
* @param[in]	chx:spi通道，0~1
* @param[in]	buf:指向数据缓冲区
* @param[in]	len:要读取的数据长度
* @return		none
* @note			阻塞式，单工接收
*/
void spi_bulk_read(uint32_t chx,uint8_t *buf,uint32_t len)
{
	DEV_SPIn_RegDef_f *spi = _get_spi_handle(chx);

	spi->CTL_f.SPI_TX_EN = Disable;
	spi->RX_NUM = DEV_SPIn_RX_NUM_RX_START | len;
	while(len--)
	{
		while(spi->STA_f.RX_EMPTY);
		*buf++ = spi->RX_DAT;
	}
	spi->CTL_f.SPI_TX_EN = Enable;
}
