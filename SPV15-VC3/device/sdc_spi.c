/**
* @file  		spi_sdc.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2025-05-14 18:03
* @version     	V0.0
* @copyright    Copyright (c) 2017-2025  SpaceTouch Inc.
*/
#include "sdc_spi.h"
#include "norflash.h"
#include "kss.h"
#include "device_resource.h"
#include "ioctl_cmds.h"
#include "errno.h"
#include "errno-base.h"
#include "app_config.h"

#if SPI_SDC_EN ==1

#define LOG_TAG_CONST       DEV
#define LOG_TAG             "[DEV]"
#include "log.h"
#include "app_config.h"

#define	SPI_SD_DEBUG	(0)

#define	NCR_MAX			(8)

#define SD_CRC_EN		(0)
#if SD_CRC_EN
#include "crc16.h"
#endif

uint8_t crc7_fast(uint8_t *buf,uint32_t len)
{
	static const uint8_t crc7_table[256] =
	{
	    0x00,0x12,0x24,0x36,0x48,0x5a,0x6c,0x7e,0x90,0x82,0xb4,0xa6,0xd8,0xca,0xfc,0xee,
	    0x32,0x20,0x16,0x04,0x7a,0x68,0x5e,0x4c,0xa2,0xb0,0x86,0x94,0xea,0xf8,0xce,0xdc,
	    0x64,0x76,0x40,0x52,0x2c,0x3e,0x08,0x1a,0xf4,0xe6,0xd0,0xc2,0xbc,0xae,0x98,0x8a,
	    0x56,0x44,0x72,0x60,0x1e,0x0c,0x3a,0x28,0xc6,0xd4,0xe2,0xf0,0x8e,0x9c,0xaa,0xb8,
	    0xc8,0xda,0xec,0xfe,0x80,0x92,0xa4,0xb6,0x58,0x4a,0x7c,0x6e,0x10,0x02,0x34,0x26,
	    0xfa,0xe8,0xde,0xcc,0xb2,0xa0,0x96,0x84,0x6a,0x78,0x4e,0x5c,0x22,0x30,0x06,0x14,
	    0xac,0xbe,0x88,0x9a,0xe4,0xf6,0xc0,0xd2,0x3c,0x2e,0x18,0x0a,0x74,0x66,0x50,0x42,
	    0x9e,0x8c,0xba,0xa8,0xd6,0xc4,0xf2,0xe0,0x0e,0x1c,0x2a,0x38,0x46,0x54,0x62,0x70,
	    0x82,0x90,0xa6,0xb4,0xca,0xd8,0xee,0xfc,0x12,0x00,0x36,0x24,0x5a,0x48,0x7e,0x6c,
	    0xb0,0xa2,0x94,0x86,0xf8,0xea,0xdc,0xce,0x20,0x32,0x04,0x16,0x68,0x7a,0x4c,0x5e,
	    0xe6,0xf4,0xc2,0xd0,0xae,0xbc,0x8a,0x98,0x76,0x64,0x52,0x40,0x3e,0x2c,0x1a,0x08,
	    0xd4,0xc6,0xf0,0xe2,0x9c,0x8e,0xb8,0xaa,0x44,0x56,0x60,0x72,0x0c,0x1e,0x28,0x3a,
	    0x4a,0x58,0x6e,0x7c,0x02,0x10,0x26,0x34,0xda,0xc8,0xfe,0xec,0x92,0x80,0xb6,0xa4,
	    0x78,0x6a,0x5c,0x4e,0x30,0x22,0x14,0x06,0xe8,0xfa,0xcc,0xde,0xa0,0xb2,0x84,0x96,
	    0x2e,0x3c,0x0a,0x18,0x66,0x74,0x42,0x50,0xbe,0xac,0x9a,0x88,0xf6,0xe4,0xd2,0xc0,
	    0x1c,0x0e,0x38,0x2a,0x54,0x46,0x70,0x62,0x8c,0x9e,0xa8,0xba,0xc4,0xd6,0xe0,0xf2
	};

    uint8_t crc = 0;
    for(uint32_t i=0;i<len;i++)
    {
        crc ^= buf[i];
        crc = crc7_table[crc];
    }
    crc >>= 1;
    return crc;
}
static void create_cmd(uint32_t cmd_idx,uint32_t arg,uint8_t *cmd_buf)
{
	cmd_idx &= 0x3ful;
	cmd_buf[0] = 0x40 | cmd_idx;
	cmd_buf[1] = (arg >> 24) & 0xfful;
	cmd_buf[2] = (arg >> 16) & 0xfful;
	cmd_buf[3] = (arg >> 8) & 0xfful;
	cmd_buf[4] = (arg >> 0) & 0xfful;
	uint8_t crc7 = crc7_fast(cmd_buf, 5);
	cmd_buf[5] = (crc7 << 1) | 0x1;
}

static void print_r1(uint8_t r1)
{
#if SPI_SD_DEBUG
	debug("----------R1=0x%02x----------\r\n",r1);
	if(r1 == 0)
	{
		debug("R1 NO ERROR!\r\n");
	}
	else
	{
		if(r1 & (1u << 0))
		{
			debug("R1:In IDLE State\r\n");
		}
		if(r1 & (1u << 1))
		{
			debug("R1:Erase Reset\r\n");
		}
		if(r1 & (1u << 2))
		{
			debug("R1:Illegal Command\r\n");
		}
		if(r1 & (1u << 3))
		{
			debug("R1:Com CRC ERROR\r\n");
		}
		if(r1 & (1u << 4))
		{
			debug("R1:Erase Seq ERROR\r\n");
		}
		if(r1 & (1u << 5))
		{
			debug("R1:Address Error\r\n");
		}
		if(r1 & (1u << 6))
		{
			debug("R1:Parameter Error\r\n");
		}
	}
	debug("---------------------------\r\n");
#endif
}

//GO_IDLE_STATE
int spi_sd_cmd0(uint32_t sdspi_ch,uint8_t *r1_buf)
{
	const uint8_t cmd0[6] = {0x40,0x00,0x00,0x00,0x00,0x95};
	uint8_t tx_buf[8];
	uint8_t rx_buf[8];
	uint8_t r1 = 0;

	brom_memcpy(tx_buf,(void *)cmd0,6);

	spi_nss_ctrl(sdspi_ch,Enable);

	spi_bulk_transfer(sdspi_ch, tx_buf, rx_buf, 6);

	uint32_t ncr = 0;
	do
	{
		r1 = spi_transfer(sdspi_ch, 0xff);
		if((r1 & 0x80) == 0)
		{
			break;
		}
		ncr++;
	}while(ncr < NCR_MAX);

	if(ncr >= NCR_MAX)
	{
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_RSP_TIMEOUT;	//响应超时
	}

	spi_transfer(sdspi_ch, 0xff);	//附加8个时钟

	spi_nss_ctrl(sdspi_ch,Disable);

#if SPI_SD_DEBUG
	debug("cmd0 r1=0x%02x\r\n",r1);
#endif

	r1_buf[0] = r1;

	if(r1 & 0xfe)	//bit7~bit1 should be zero
	{
		print_r1(r1);
		return EC_RSP_ERROR;
	}

	return EC_NONE;
}

//SEND_IF_COND
int spi_sd_cmd8(uint32_t sdspi_ch,uint32_t arg,uint8_t *r7_buf)
{
	uint8_t tx_buf[8];
	uint8_t rx_buf[8];
	uint8_t r1 = 0;

	create_cmd(8, arg, tx_buf);

	spi_nss_ctrl(sdspi_ch,Enable);

	spi_bulk_transfer(sdspi_ch, tx_buf, rx_buf, 6);

	uint32_t ncr = 0;
	do
	{
		r1 = spi_transfer(sdspi_ch, 0xff);
		if((r1 & 0x80) == 0)
		{
			break;
		}
		ncr++;
	}while(ncr < NCR_MAX);

	if(ncr >= NCR_MAX)
	{
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_RSP_TIMEOUT;	//响应超时
	}

	r7_buf[0] = r1;

	brom_memset(tx_buf,0xff,4);

	spi_bulk_transfer(sdspi_ch,tx_buf,r7_buf+1,4);

	spi_transfer(sdspi_ch, 0xff);	//附加8个时钟

	spi_nss_ctrl(sdspi_ch,Disable);

#if SPI_SD_DEBUG
	debug("cmd8 r7=");
	for(uint32_t i=0;i<5;i++)
	{
		debug("0x%02x ",r7_buf[i]);
	}
	debug("\r\n");
#endif

	if(r1 & 0xfe)	//bit7~bit1 should be zero
	{
		print_r1(r1);
		return EC_RSP_ERROR;
	}

	return EC_NONE;
}


//SEND_CSD
int spi_sd_cmd9(uint32_t sdspi_ch,uint8_t *r1_buf,uint8_t *csd_buf)
{
	uint8_t tx_buf[8];
	uint8_t rx_buf[8];
	uint8_t r1 = 0;

	create_cmd(9, 0, tx_buf);

	spi_nss_ctrl(sdspi_ch,Enable);

	spi_bulk_transfer(sdspi_ch, tx_buf, rx_buf, 6);

	uint32_t ncr = 0;
	do
	{
		r1 = spi_transfer(sdspi_ch, 0xff);
		if((r1 & 0x80) == 0)
		{
			break;
		}
		ncr++;
	}while(ncr < NCR_MAX);

	if(ncr >= NCR_MAX)
	{
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_RSP_TIMEOUT;	//响应超时
	}

	r1_buf[0] = r1;

	if(r1)	//bit7~bit0 should be zero
	{
		print_r1(r1);
		return EC_RSP_ERROR;
	}

	uint64_t end_time = brom_get_cycle() + 1000000 * (SoC_Runtime->Sysclk_Frequency/MHZ);	//100mS
	uint32_t flag_timeout = 1;
	do
	{
		uint8_t data_token = spi_transfer(sdspi_ch, 0xff);
		if(data_token == 0xfe)
		{
			flag_timeout = 0;
			break;
		}
	}while(brom_get_cycle() < end_time);

	if(flag_timeout)
	{
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_TOKEN_TIMEOUT;
	}

	brom_memset(tx_buf,0xff,8);

	//获取128bit 数据
	spi_bulk_transfer(sdspi_ch,tx_buf,csd_buf,8);
	spi_bulk_transfer(sdspi_ch,tx_buf,csd_buf+8,8);

	//获取数据CRC
	spi_bulk_transfer(sdspi_ch, tx_buf, rx_buf, 2);

#if SD_CRC_EN
	uint16_t crc16 = 0;
	crc16 = rx_buf[0];
	crc16 <<= 8;
	crc16 |= rx_buf[1];

#if SPI_SD_DEBUG
	debug("data crc16=0x%04x\r\n",crc16);
#endif

	uint16_t crc16_verify = kiwi_crc16_sdlc(csd_buf, 16);

	if(crc16 != crc16_verify)
	{
#if SPI_SD_DEBUG
		debug("CRC ERROR:crc16=0x%04x,crc16_verify=0x%04x\r\n",crc16,crc16_verify);
#endif
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_DATA_READ_CRC;
	}
#endif

	spi_transfer(sdspi_ch, 0xff);	//附加8个时钟

	spi_nss_ctrl(sdspi_ch,Disable);

#if SPI_SD_DEBUG
	debug("cmd9 csd=");
	for(uint32_t i=0;i<16;i++)
	{
		debug("0x%02x ",csd_buf[i]);
	}
	debug("\r\n");
#endif

	return EC_NONE;
}


//SEND_CID
int spi_sd_cmd10(uint32_t sdspi_ch,uint8_t *r1_buf,uint8_t *cid_buf)
{
	uint8_t tx_buf[8];
	uint8_t rx_buf[8];
	uint8_t r1 = 0;

	create_cmd(10, 0, tx_buf);

	spi_nss_ctrl(sdspi_ch,Enable);

	spi_bulk_transfer(sdspi_ch, tx_buf, rx_buf, 6);

	uint32_t ncr = 0;
	do
	{
		r1 = spi_transfer(sdspi_ch, 0xff);
		if((r1 & 0x80) == 0)
		{
			break;
		}
		ncr++;
	}while(ncr < NCR_MAX);

	if(ncr >= NCR_MAX)
	{
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_RSP_TIMEOUT;	//响应超时
	}

	r1_buf[0] = r1;

	if(r1)	//bit7~bit0 should be zero
	{
		print_r1(r1);
		return EC_RSP_ERROR;
	}

	uint64_t end_time = brom_get_cycle() + 1000000 * (SoC_Runtime->Sysclk_Frequency/MHZ);	//100mS
	uint32_t flag_timeout = 1;
	do
	{
		uint8_t data_token = spi_transfer(sdspi_ch, 0xff);
		if(data_token == 0xfe)
		{
			flag_timeout = 0;
			break;
		}
	}while(brom_get_cycle() < end_time);

	if(flag_timeout)
	{
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_TOKEN_TIMEOUT;
	}

	brom_memset(tx_buf,0xff,8);

	//获取128bit 数据
	spi_bulk_transfer(sdspi_ch,tx_buf,cid_buf,8);
	spi_bulk_transfer(sdspi_ch,tx_buf,cid_buf+8,8);

	//获取数据CRC
	spi_bulk_transfer(sdspi_ch, tx_buf, rx_buf, 2);

#if SD_CRC_EN
	uint16_t crc16 = 0;
	crc16 = rx_buf[0];
	crc16 <<= 8;
	crc16 |= rx_buf[1];

#if SPI_SD_DEBUG
	debug("data crc16=0x%04x\r\n",crc16);
#endif

	uint16_t crc16_verify = kiwi_crc16_sdlc(cid_buf, 16);

	if(crc16 != crc16_verify)
	{
#if SPI_SD_DEBUG
		debug("CRC ERROR:crc16=0x%04x,crc16_verify=0x%04x\r\n",crc16,crc16_verify);
#endif
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_DATA_READ_CRC;
	}
#endif
	spi_transfer(sdspi_ch, 0xff);	//附加8个时钟

	spi_nss_ctrl(sdspi_ch,Disable);

#if SPI_SD_DEBUG
	debug("cmd10 cid=");
	for(uint32_t i=0;i<16;i++)
	{
		debug("0x%02x ",cid_buf[i]);
	}
	debug("\r\n");
#endif

	return EC_NONE;
}

//STOP_TRANSMISSION
int spi_sd_cmd12(uint32_t sdspi_ch,uint8_t *r1_buf)
{
	uint8_t tx_buf[8];
	uint8_t rx_buf[8];
	uint8_t r1 = 0;

	create_cmd(12, 0, tx_buf);

	spi_nss_ctrl(sdspi_ch,Enable);

	spi_bulk_transfer(sdspi_ch, tx_buf, rx_buf, 6);

	uint32_t ncr = 0;
	uint8_t tmp[2] = {0};
	tmp[0] = spi_transfer(sdspi_ch, 0xff);
	do
	{
		tmp[1] = spi_transfer(sdspi_ch, 0xff);
		if(((tmp[0] & 0x80) == 0) && (tmp[1] == 0xff))	//确认停止命令生效，进入空闲
		{
			r1 = tmp[0];
			break;
		}
		else
		{
			tmp[0] = tmp[1];
		}
		ncr++;
	}while(ncr < NCR_MAX);

	if(ncr >= NCR_MAX)
	{
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_RSP_TIMEOUT;	//响应超时
	}

	spi_transfer(sdspi_ch, 0xff);	//附加8个时钟

	spi_nss_ctrl(sdspi_ch,Disable);

#if SPI_SD_DEBUG
	debug("cmd12 r1=0x%02x\r\n",r1);
#endif

	r1_buf[0] = r1;

	if(r1)	//bit7~bit0 should be zero
	{
		print_r1(r1);
		return EC_RSP_ERROR;
	}

	return EC_NONE;
}


//APP_CMD
int spi_sd_cmd55(uint32_t sdspi_ch,uint8_t *r1_buf)
{
	uint8_t tx_buf[8];
	uint8_t rx_buf[8];
	uint8_t r1 = 0;

	create_cmd(55, 0, tx_buf);

	spi_nss_ctrl(sdspi_ch,Enable);

	spi_bulk_transfer(sdspi_ch, tx_buf, rx_buf, 6);

	uint32_t ncr = 0;
	do
	{
		r1 = spi_transfer(sdspi_ch, 0xff);
		if((r1 & 0x80) == 0)
		{
			break;
		}
		ncr++;
	}while(ncr < NCR_MAX);

	if(ncr >= NCR_MAX)
	{
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_RSP_TIMEOUT;	//响应超时
	}

	spi_transfer(sdspi_ch, 0xff);	//附加8个时钟

	spi_nss_ctrl(sdspi_ch,Disable);

#if SPI_SD_DEBUG
	debug("cmd55 r1=0x%02x\r\n",r1);
#endif

	r1_buf[0] = r1;

	if(r1 & 0xfe)	//bit7~bit1 should be zero
	{
		print_r1(r1);
		return EC_RSP_ERROR;
	}

	return EC_NONE;
}

//SD_SEND_OP_COND
int spi_sd_acmd41(uint32_t sdspi_ch,uint32_t arg,uint8_t *r1_buf)
{
	uint8_t tx_buf[8];
	uint8_t rx_buf[8];
	uint8_t r1 = 0;

	create_cmd(41, arg, tx_buf);

	spi_nss_ctrl(sdspi_ch,Enable);

	spi_bulk_transfer(sdspi_ch, tx_buf, rx_buf, 6);
	uint32_t ncr = 0;
	do
	{
		r1 = spi_transfer(sdspi_ch, 0xff);
		if((r1 & 0x80) == 0)
		{
			break;
		}
		ncr++;
	}while(ncr < NCR_MAX);

	if(ncr >= NCR_MAX)
	{
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_RSP_TIMEOUT;	//响应超时
	}

	spi_transfer(sdspi_ch, 0xff);	//附加8个时钟

	spi_nss_ctrl(sdspi_ch,Disable);

#if SPI_SD_DEBUG
	debug("acmd41 r1=0x%02x\r\n",r1);
#endif

	r1_buf[0] = r1;

	if(r1 & 0xfe)	//bit7~bit1 should be zero
	{
		print_r1(r1);
		return EC_RSP_ERROR;
	}

	return EC_NONE;
}

//READ_OCR
int spi_sd_cmd58(uint32_t sdspi_ch,uint8_t *r3_buf)
{
	uint8_t tx_buf[8];
	uint8_t rx_buf[8];
	uint8_t r1 = 0;

	create_cmd(58, 0, tx_buf);

	spi_nss_ctrl(sdspi_ch,Enable);

	spi_bulk_transfer(sdspi_ch, tx_buf, rx_buf, 6);

	uint32_t ncr = 0;
	do
	{
		r1 = spi_transfer(sdspi_ch, 0xff);
		if((r1 & 0x80) == 0)
		{
			break;
		}
		ncr++;
	}while(ncr < NCR_MAX);

	if(ncr >= NCR_MAX)
	{
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_RSP_TIMEOUT;	//响应超时
	}

	r3_buf[0] = r1;

	brom_memset(tx_buf,0xff,4);

	spi_bulk_transfer(sdspi_ch,tx_buf,r3_buf+1,4);

	spi_transfer(sdspi_ch, 0xff);	//附加8个时钟

	spi_nss_ctrl(sdspi_ch,Disable);

#if SPI_SD_DEBUG
	debug("cmd58 r3=");
	for(uint32_t i=0;i<5;i++)
	{
		debug("0x%02x ",r3_buf[i]);
	}
	debug("\r\n");
#endif

	if(r1)	//bit7~bit0 should be zero
	{
		print_r1(r1);
		return EC_RSP_ERROR;
	}

	return EC_NONE;
}

//CRC_ON_OFF
int spi_sd_cmd59(uint32_t sdspi_ch,uint32_t crc_on,uint8_t *r1_buf)
{
	uint8_t tx_buf[8];
	uint8_t rx_buf[8];
	uint8_t r1 = 0;

	uint32_t arg = crc_on ? 1 : 0;

	create_cmd(59, arg, tx_buf);

	spi_nss_ctrl(sdspi_ch,Enable);

	spi_bulk_transfer(sdspi_ch, tx_buf, rx_buf, 6);

	uint32_t ncr = 0;
	do
	{
		r1 = spi_transfer(sdspi_ch, 0xff);
		if((r1 & 0x80) == 0)
		{
			break;
		}
		ncr++;
	}while(ncr < NCR_MAX);

	if(ncr >= NCR_MAX)
	{
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_RSP_TIMEOUT;	//响应超时
	}

	spi_transfer(sdspi_ch, 0xff);	//附加8个时钟

	spi_nss_ctrl(sdspi_ch,Disable);

#if SPI_SD_DEBUG
	debug("cmd59 r1=0x%02x\r\n",r1);
#endif

	r1_buf[0] = r1;

	if(r1 & 0xfe)	//bit7~bit1 should be zero
	{
		print_r1(r1);
		return EC_RSP_ERROR;
	}

	return EC_NONE;
}

void sdc_spi_init(spi_platform_data_t *spi_platform_data,uint32_t baud)
{
	uint32_t chx = spi_platform_data->chx;
	if(baud > SoC_Runtime->Osc_Audio_Frequency)
	{
		baud = SoC_Runtime->Osc_Audio_Frequency;
	}
	else if(baud < (SoC_Runtime->Osc_Audio_Frequency / 256))
	{
		baud = SoC_Runtime->Osc_Audio_Frequency / 256;
	}
	uint32_t spi_div = SoC_Runtime->Osc_Audio_Frequency / baud;


	DEV_SPIn_RegDef_f *spi;
	if(chx == 0)
	{
		spi = DEV_SPI0;
	}
	else if(chx == 1)
	{
		spi = DEV_SPI1;
	}

	DEV_GPIO->CTL[spi_platform_data->nss_pin_num] = spi_platform_data->nss_pin_mfp;
	DEV_GPIO->CTL[spi_platform_data->sck_pin_num] = spi_platform_data->sck_pin_mfp;
	DEV_GPIO->CTL[spi_platform_data->mosi_pin_num] = spi_platform_data->mosi_pin_mfp;
	DEV_GPIO->CTL[spi_platform_data->miso_pin_num] = spi_platform_data->miso_pin_mfp|DEV_GPIO_CTL_PU_ENABLE;



	if(chx == 0)
	{


		DEV_CMU->SPInCLK[0] = ((spi_div - 1) << 4) | DEV_CMU_SPInCLK_SEL_OSC_AUDIO;
		DEV_CMU->CLKEN0_f.SPI0 = Enable;
		DEV_RMU->RSTEN0_f.SPI0 = Enable;
	}
	else if(chx == 1)
	{

		DEV_CMU->SPInCLK[1] = ((spi_div - 1) << 4) | DEV_CMU_SPInCLK_SEL_OSC_AUDIO;
		DEV_CMU->CLKEN0_f.SPI1 = Enable;
		DEV_RMU->RSTEN0_f.SPI1 = Enable;
	}

	spi->CTL =
			DEV_SPIn_CTL_SPI_RX_EN_ENABLE	|
			DEV_SPIn_CTL_SPI_TX_EN_ENABLE	|
			DEV_SPIn_CTL_SPI_EN_ENABLE;


	uint64_t t_end = brom_get_cycle() + (baud/MHZ  + 1) * (SoC_Runtime->Sysclk_Frequency/MHZ);
	while(brom_get_cycle() < t_end);
}


static int32_t sdcspi_dev_online(const dev_node_t *node)
{
	return 1;
}

static int32_t sdcspi_dev_init(const dev_node_t *node, void *arg)
{
	spisdc_dev_platform_data_t * platform_data = (spisdc_dev_platform_data_t *)node->priv_data;

	sdc_spi_init(&platform_data->spi_data,400000);
	return ENONE;
}
static int32_t sdcspi_dev_open(const char *name, device_t **device, void *arg)
{
	//分配device
	if(NULL == *device)
	{
		*device = device_hdl_malloc();
		if(NULL == *device)
		{
			log_debug("spi alloc dev handle failed.\r\n");
			return -ENOMEM;
		}
		brom_memset(*device,0,sizeof(device_t));
	}

	if(atomic_read(&(*device)->ref) == 0)	//设备未打开过
	{
		log_debug("first open spi.\r\n");
		atomic_inc(&(*device)->ref);
		dev_node_t *pdev_node = dev_find_by_name(name);
		(*device)->ops = pdev_node->ops;
		(*device)->platform_data = (spisdc_dev_platform_data_t *)pdev_node->priv_data;

		spisdc_dev_platform_data_t *platform_data = (spisdc_dev_platform_data_t *)((*device)->platform_data);
		int sdspi_ch = platform_data->spi_data.chx;
		sdcard_info_t *sdcard_info = &platform_data->sdcard_info;

		int err = 0;
		sdcard_info->flag_hc_card = 0;

		uint8_t r1 = 0;
		uint8_t r3[5] = {0};
		uint8_t r7[5] = {0};
		sdc_spi_init(&platform_data->spi_data,400000);
		spi_nss_ctrl(sdspi_ch,Enable);
		//80个时钟，用于上电
		for(uint32_t i=0;i<10;i++)
		{
			spi_transfer(sdspi_ch, 0xff);
		}
		spi_nss_ctrl(sdspi_ch,Disable);
		//发送CMD0
		err = spi_sd_cmd0(sdspi_ch,&r1);
		if(err)
		{
			return -1;
		}

#if SD_CRC_EN
		//发送CMD59，开启CRC
		err = spi_sd_cmd59(sdspi_ch,&r1);
		{
			if(err)
			{
				return EC_INIT_FAIL;
			}
		}
#endif

		//发送CMD8
		err = spi_sd_cmd8(sdspi_ch,(1u<<8)|0x56,r7);	//VHS:2.7~3.6,Check pattern:0x56

		if(err)
		{
			return -2;
		}

		if(r7[4] != 0x56)	//检查check pattern
		{
			return -3;
		}


		//循环发送ACMD41，直到初始化完成
		uint64_t end_time = brom_get_cycle() + 500000 * (SoC_Runtime->Sysclk_Frequency/MHZ);	//500mS
		uint32_t flag_timeout = 1;
		do
		{
			err = spi_sd_cmd55(sdspi_ch,&r1);

			if(err)
			{
				return -4;
			}

			err = spi_sd_acmd41(sdspi_ch,(1ul<<30),&r1);	//HCS=1

			if(err)
			{
				return -5;
			}

			if((r1 & 0x01) == 0)	//初始化完成
			{
				flag_timeout = 0;
				break;
			}
		}while(brom_get_cycle() < end_time);

		if(flag_timeout)
		{
			return -6;
		}


		//发送CMD58，读取OCD
		err = spi_sd_cmd58(sdspi_ch,r3);

		if(err)
		{
			return -7;
		}

		uint32_t ocr =
				((uint32_t)r3[1] << 24)	|
				((uint32_t)r3[2] << 16)	|
				((uint32_t)r3[3] << 8)	|
				((uint32_t)r3[4] << 0);

		if(ocr & (1ul<<31))	//Card power up status bit(busy) show be 1
		{
			if(ocr & (1ul << 30))	//Card Capacity Status(CCS)
			{
				sdcard_info->flag_hc_card = 1;
	#if SPI_SD_DEBUG
				debug("CCS=1,SDHC/SDXC.\r\n");
	#endif
			}
			else
			{
	#if SPI_SD_DEBUG
				debug("CCS=0,SDSC.\r\n");
	#endif
			}
		}
		else
		{
	#if SPI_SD_DEBUG
			debug("ERROR:The card has nor finished the power up routine!");
	#endif
			return -8;
		}

		//读取CSD
		err = spi_sd_cmd9(sdspi_ch,&r1,sdcard_info->csd);

		if(err)
		{
			return -9;
		}

	#if SPI_SD_DEBUG
		print_csd_info(sdcard_info.csd);
	#endif

		//读取CID
		err = spi_sd_cmd10(sdspi_ch,&r1,sdcard_info->cid);

		if(err)
		{
			return -10;
		}


		spi_deinit(sdspi_ch);
		sdc_spi_init(&platform_data->spi_data,(uint32_t)arg);
	}
	return ENONE;
}

static int32_t sdcspi_read(device_t *device, void *buf, uint32_t len, uint32_t offset)
{
	return 0;
}

static int32_t sdcspi_write(device_t *device, void *buf, uint32_t len, uint32_t offset)
{
	return -1;
}

static int32_t sdcspi_bulk_read(device_t *device, void *buf, uint32_t block_count, uint32_t sector)
{
	spisdc_dev_platform_data_t *platform_data = (spisdc_dev_platform_data_t *)device->platform_data;
	int sdspi_ch = platform_data->spi_data.chx;
	sdcard_info_t *sdcard_info = &platform_data->sdcard_info;

	uint8_t tx_buf[8];
	uint8_t rx_buf[8];
	uint8_t r1 = 0;

	if(!sdcard_info->flag_hc_card)	//sdsc
	{
		sector *= 512;	//Block地址转字节地址
	}
	create_cmd(18, sector, tx_buf);	//CMD18,READ_MULTIPLE_BLOCK
	spi_nss_ctrl(sdspi_ch,Enable);
	spi_bulk_transfer(sdspi_ch, tx_buf, rx_buf, 6);

	uint32_t ncr = 0;
	do
	{
		r1 = spi_transfer(sdspi_ch, 0xff);
		if((r1 & 0x80) == 0)
		{
			break;
		}
		ncr++;
	}while(ncr < NCR_MAX);

	if(ncr >= NCR_MAX)
	{
		spi_nss_ctrl(sdspi_ch,Disable);
		return EC_RSP_TIMEOUT;	//响应超时
	}

	if(r1)	//bit7~bit0 should be zero
	{
		spi_nss_ctrl(sdspi_ch,Disable);
		print_r1(r1);
		return EC_RSP_ERROR;
	}

	for(uint32_t cnt=0;cnt<block_count;cnt++)
	{
		uint64_t end_time = brom_get_cycle() + 1000000 * (SoC_Runtime->Sysclk_Frequency/MHZ);	//100mS
		uint32_t flag_timeout = 1;
		do
		{
			uint8_t data_token = spi_transfer(sdspi_ch, 0xff);
			if(data_token == 0xfe)
			{
				flag_timeout = 0;
				break;
			}
		}while(brom_get_cycle() < end_time);

		if(flag_timeout)
		{
			spi_nss_ctrl(sdspi_ch,Disable);
			return EC_TOKEN_TIMEOUT;
		}

		brom_memset(tx_buf,0xff,8);
		for(uint32_t i=0;i<512;i+=8)
		{
			spi_bulk_transfer(sdspi_ch, tx_buf, buf + i, 8);
		}

		spi_bulk_transfer(sdspi_ch, tx_buf, rx_buf, 2);

#if SD_CRC_EN
		uint16_t crc16 = 0;
		crc16 = rx_buf[0];
		crc16 <<= 8;
		crc16 |= rx_buf[1];
#if SPI_SD_DEBUG
		debug("data crc16=0x%04x\r\n",crc16);
#endif

		uint16_t crc16_verify = kiwi_crc16_sdlc(buf, 512);

		if(crc16 != crc16_verify)
		{
#if SPI_SD_DEBUG
			debug("CRC ERROR:crc16=0x%04x,crc16_verify=0x%04x\r\n",crc16,crc16_verify);
#endif
			spi_nss_ctrl(sdspi_ch,Disable);
			return EC_DATA_READ_CRC;
		}
#endif
		buf += 512;	//数据指针后移512byte
	}

	spi_transfer(sdspi_ch, 0xff);	//附加8个时钟

	spi_nss_ctrl(sdspi_ch,Disable);

	spi_sd_cmd12(sdspi_ch,&r1);	//发送CMD12停止数据读取

	return EC_NONE;
}

static int32_t sdcspi_bulk_write(device_t *device, void *buf, uint32_t len, uint32_t sector)
{
	return -1;
}

static int32_t sdcspi_dev_ioctl(device_t *device, uint32_t cmd, uint32_t arg)
{
//	spisdc_dev_platform_data_t *platform_data = (spisdc_dev_platform_data_t *)device->platform_data;
//	int sdspi_ch = platform_data->spi_data.chx;
//	sdcard_info_t *sdcard_info = &platform_data->sdcard_info;

	return 0;
}

static int32_t sdcspi_dev_close(device_t *device)
{
	if(NULL == device)
	{
		return -E_PDEV_ILL;
	}
	if(atomic_dec_and_test(&device->ref))
	{
		device_hdl_free(device);
	}
	return ENONE;
}
const device_operations_t sdcspi_ops =
{
	.online		=	sdcspi_dev_online,
	.init		=	sdcspi_dev_init,
	.open		=	sdcspi_dev_open,
	.read		=	sdcspi_read,
	.write		=	sdcspi_write,
	.bulk_read	=	sdcspi_bulk_read,
	.bulk_write	=	sdcspi_bulk_write,
	.seek		=	NULL,
	.ioctl		=	sdcspi_dev_ioctl,
	.close		=	sdcspi_dev_close
};
#endif
