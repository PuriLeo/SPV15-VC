#include "norflash.h"
#include "device_resource.h"
#include "ioctl_cmds.h"
#include "errno.h"
#include "errno-base.h"


#define LOG_TAG_CONST       DEV
#define LOG_TAG             "[DEV]"
#include "log.h"
#include "app_config.h"


#define	NORFLASH_SUPPORT_PAGE_ERASE		(0)
#define	NORFLASH_SUPPORT_4BYTE_ADDR		(0)


//spi flash command table
#define		SF_WRITE_ENABLE	       		0x06
#define		SF_WRITE_DISABLE	   		0x04
#define		SF_READ_STATUS_S7_S0		0x05
#define		SF_READ_STATUS_S15_S8		0x35
#define		SF_WRITE_STATUS_S7_S0		0x01
#define		SF_WRITE_STATUS_S15_S8		0x31
#define		SF_READ	   					0x03		//Read Data
#define		SF_FREAD	   				0x0B		//Fast Read
#define		SF_DREAD					0x3B		//Fast Read Dual Output
#define		SF_PAGE_PROGRAM				0x02		//MAX:256 BYTE
#define		SF_ERASE_PAGE				0x81		//256 BYTE
#define		SF_ERASE_SECTOR	   			0x20		//4k
#define		SF_ERASE_BLOCK_32K 			0x52		//32k
#define		SF_ERASE_BLOCK_64K	   		0xD8		//64k
#define		SF_READ_ID	       			0x9F		//3 BYTE
#define		SF_ERASE_CHIP	   			0xC7		//erase all
#define		SF_DP						0xB9		//Deep Power-down (DP)
#define		SF_RDP						0xAB		//Release from Deep Power-down (RDP)

#define 	SF_REAS_STATUS_S16_S23		0x15
#define 	SF_WRITE_STATUS_S16_S23		0x11
#define 	SF_READ_EXTEND_ADDR_REG		0XC8
#define 	SF_WRITE_EXTEND_ADDR_REG	0XC5
#define		SF_ENTER_4BYTE_ADDR_MODE	0xB7
#define		SF_EXIT_4BYTE_ADDR_MODE		0xE9


#define	SF_PAGE_SIZE			(256ul)
#define	SF_SECTOR_SIZE			(4 * 1024ul)	//flash sector size
#define	SF_BLOCK_32K_SIZE		(32 * 1024ul)	//flash half block szie
#define	SF_BLOCK_64K_SIZE		(64 * 1024ul)	//flash block size

static const uint32_t spi_baud_div_tbl[] =
{
	(48 - 1),	//Spi_Baud_1M
	(24 - 1),	//Spi_Baud_2M
	(12 - 1),	//Spi_Baud_4M
	(6 - 1),	//Spi_Baud_8M
	(4 - 1),	//Spi_Baud_12M
	(3 - 1),	//Spi_Baud_16M
	(2 - 1),	//Spi_Baud_24M
	(1 - 1)		//Spi_Baud_48M
};

typedef struct
{
	DEV_SPIn_RegDef_f *spi;
	uint8_t flag_dual_io;
	uint8_t nss_pin_num;
}spi_info_t;

static spi_info_t _spi_info;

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
* @brief      	硬件SPI初始化
* @details		硬件SPI初始化
* @param[in]	none
* @return		none
* @note			none
*/
static void nor_spi_init(norflash_dev_platform_data_t *platform_data)
{
	spi_platform_data_t *spi_data = &platform_data->spi_data;
	uint32_t chx = spi_data->chx;
	uint32_t baud_level = spi_data->baud;
	if(baud_level >= ARRAY_LEN(spi_baud_div_tbl))
	{
		baud_level = ARRAY_LEN(spi_baud_div_tbl) - 1;
	}
	uint32_t spi_div = spi_baud_div_tbl[baud_level];

	DEV_SPIn_RegDef_f *spi = _get_spi_handle(chx);

	if(chx == 0)
	{
		DEV_CMU->SPInCLK[0] = (spi_div << 4) | DEV_CMU_SPInCLK_SEL_OSC_AUDIO;
		DEV_CMU->CLKEN0_f.SPI0 = Enable;
		DEV_RMU->RSTEN0_f.SPI0 = Enable;
	}
	else if(chx == 1)
	{
		DEV_CMU->SPInCLK[1] = (spi_div << 4) | DEV_CMU_SPInCLK_SEL_OSC_AUDIO;
		DEV_CMU->CLKEN0_f.SPI1 = Enable;
		DEV_RMU->RSTEN0_f.SPI1 = Enable;
	}

	DEV_GPIO->CTL[spi_data->nss_pin_num] = DEV_GPIO_CTL_OE_ENABLE | DEV_GPIO_CTL_O;
	DEV_GPIO->CTL[spi_data->sck_pin_num] = spi_data->sck_pin_mfp;

	uint32_t spi_ctl_tmp = 0;
	if(spi_data->flag_3_wire)
	{
		DEV_GPIO->CTL[spi_data->mosi_pin_num] = spi_data->mosi_pin_mfp | DEV_GPIO_CTL_PU_ENABLE;
		spi_ctl_tmp |= DEV_SPIn_CTL_DIO_MODE_3WIRESPI;
	}
	else
	{
		DEV_GPIO->CTL[spi_data->mosi_pin_num] = spi_data->mosi_pin_mfp;
		DEV_GPIO->CTL[spi_data->miso_pin_num] = spi_data->miso_pin_mfp | DEV_GPIO_CTL_PU_ENABLE;
	}

	spi_ctl_tmp |= DEV_SPIn_CTL_CS_MODE_HARDWARE | DEV_SPIn_CTL_SPI_EN_ENABLE;

	spi->CTL = spi_ctl_tmp;

	_spi_info.spi = spi;
	_spi_info.flag_dual_io = spi_data->flag_dual_io;
	_spi_info.nss_pin_num = spi_data->nss_pin_num;
}
/**
* @brief      	硬件SPI0卸载
* @details		硬件SPI0卸载。相关IO恢复成NORC的复用功能
* @param[in]	none
* @return		none
* @note			none
*/
static void nor_spi_deinit(norflash_dev_platform_data_t *platform_data)
{
	spi_platform_data_t *spi_data = &platform_data->spi_data;
	uint32_t chx = spi_data->chx;
	if(chx == 0)
	{
		DEV_CMU->CLKEN0_f.SPI0 = Disable;
		DEV_RMU->RSTEN0_f.SPI0 = Disable;
	}
	else if(chx == 1)
	{
		DEV_CMU->CLKEN0_f.SPI1 = Disable;
		DEV_RMU->RSTEN0_f.SPI1 = Disable;
	}

	DEV_GPIO->CTL[spi_data->nss_pin_num] = 0;
	DEV_GPIO->CTL[spi_data->sck_pin_num] = 0;
	DEV_GPIO->CTL[spi_data->mosi_pin_num] = 0;
	if(!spi_data->flag_3_wire)
	{
		DEV_GPIO->CTL[spi_data->miso_pin_num] = 0;
	}
}

/**
* @brief      	NSS控制
* @details		NSS控制
* @param[in]	value	0表示低电平，非0表示高电平
* @return		none
* @note			使用GPIO模拟NSS信号
*/
__STATIC_FORCEINLINE void nor_spi_write_nss(uint8_t value)
{
	if(value)
	{
		DEV_GPIO->CTL[_spi_info.nss_pin_num] = DEV_GPIO_CTL_OE_ENABLE | DEV_GPIO_CTL_O;
	}
	else
	{
		DEV_GPIO->CTL[_spi_info.nss_pin_num] = DEV_GPIO_CTL_OE_ENABLE;
	}
}

/**
* @brief      	spi批量写数据
* @details		spi批量写数据
* @param[in]	buf:指向要发送的数据
* @param[in]	len:数据长度
* @return		none
* @note			阻塞式，单工发送
*/
static void nor_spi_bulk_write(uint8_t *buf,uint32_t len)
{
	DEV_SPIn_RegDef_f *spi = _spi_info.spi;
	spi->CTL_f.SPI_TX_EN = 1;
	while(len--)
	{
		while(spi->STA_f.TX_FULL);
		spi->TX_DAT = *buf++;
	}
	while(!spi->STA_f.TX_EMPTY);
	while(!spi->STA_f.SPI_IDLE);
	spi->CTL_f.SPI_TX_EN = 0;
}

/**
* @brief      	spi批量读数据
* @details		spi批量读数据
* @param[in]	buf:指向数据缓冲区
* @param[in]	len:要读取的数据长度
* @return		none
* @note			阻塞式，单工接收
*/
static void nor_spi_bulk_read(uint8_t *buf,uint32_t len)
{
	DEV_SPIn_RegDef_f *spi = _spi_info.spi;
	spi->CTL_f.SPI_RX_EN = 1;
	spi->RX_NUM = DEV_SPIn_RX_NUM_RX_START | len;
	while(len--)
	{
		while(spi->STA_f.RX_EMPTY);
		*buf++ = spi->RX_DAT;
	}
	spi->CTL_f.SPI_RX_EN = 0;
}

/**
* @brief      	硬件SPI0发送1byte
* @details		硬件SPI0发送1byte
* @param[in]	value	要发送的数据
* @return		none
* @note			none
*/
static void nor_spi_write_byte(uint8_t value)
{
	nor_spi_bulk_write(&value,1);
}

/**
* @brief      	硬件SPI0接收1byte
* @details		硬件SPI0接收1byte
* @param[in]	none
* @return		接收的数据
* @note			none
*/
static uint8_t nor_spi_read_byte(void)
{
	uint8_t value;
	nor_spi_bulk_read(&value,1);
	return value;
}

/**
* @brief      	进入低功耗
* @details		进入低功耗
* @param[in]	none
* @return		none
* @note			none
*/
static void sf_base_dp(void)
{
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_DP);
	nor_spi_write_nss(1);
}

/**
* @brief      	低功耗唤醒
* @details		低功耗唤醒
* @param[in]	none
* @return		none
* @note			none
*/
static void sf_base_rdp(void)
{
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_RDP);
	nor_spi_write_nss(1);
}

/**
* @brief      	读取ID
* @details		读取ID：Manufacturer ID,Memory Type ID,Capacity ID
* @param[in]	none
* @return		none
* @note			none
*/
static uint32_t sf_base_read_id(void)
{
	uint32_t id = 0;
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_READ_ID);
	id = nor_spi_read_byte();
	id <<= 8;
	id |= nor_spi_read_byte();
	id <<= 8;
	id |= nor_spi_read_byte();
	nor_spi_write_nss(1);
	return id;
}

/**
* @brief      	写使能
* @details		写使能
* @param[in]	none
* @return		none
* @note			none
*/
static void sf_base_write_enable(void)
{
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_WRITE_ENABLE);
	nor_spi_write_nss(1);
}

/**
* @brief      	写失能
* @details		写失能
* @param[in]	none
* @return		none
* @note			none
*/
static void sf_base_write_disable(void)
{
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_WRITE_DISABLE);
	nor_spi_write_nss(1);
}

/**
* @brief      	进入4byte地址模式
* @details		进入4byte地址模式
* @param[in]	none
* @return		none
* @note			none
*/
static void sf_base_enter_4byte_addr_mode(void)
{
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_ENTER_4BYTE_ADDR_MODE);
	nor_spi_write_nss(1);
}

/**
* @brief      	退出4byte地址模式
* @details		退出4byte地址模式
* @param[in]	none
* @return		none
* @note			none
*/
static void sf_base_exit_4byte_addr_mode(void)
{
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_EXIT_4BYTE_ADDR_MODE);
	nor_spi_write_nss(1);
}

/**
* @brief      	读状态寄存器S0
* @details		读状态寄存器S0
* @param[in]	none
* @return		状态寄存器S0
* @note			none
*/
static uint8_t sf_base_read_status_register_s7_s0(void)
{
	uint8_t sr = 0;
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_READ_STATUS_S7_S0);
	sr = nor_spi_read_byte();
	nor_spi_write_nss(1);
	return sr;
}

/**
* @brief      	读状态寄存器S1
* @details		读状态寄存器S1
* @param[in]	none
* @return		状态寄存器S1
* @note			none
*/
static uint8_t sf_base_read_status_register_s15_s8(void)
{
	uint8_t sr = 0;
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_READ_STATUS_S15_S8);
	sr = nor_spi_read_byte();
	nor_spi_write_nss(1);
	return sr;
}

/**
* @brief      	读状态寄存器S2
* @details		读状态寄存器S2
* @param[in]	none
* @return		状态寄存器S2
* @note			none
*/
static uint8_t sf_base_read_status_register_s23_s16(void)
{
	uint8_t sr = 0;
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_REAS_STATUS_S16_S23);
	sr = nor_spi_read_byte();
	nor_spi_write_nss(1);
	return sr;
}

/**
* @brief      	写状态寄存器S0
* @details		写状态寄存器S0
* @param[in]	状态寄存器S0
* @return		none
* @note			none
*/
static void sf_base_write_status_register_S7_S0(uint8_t sr)
{
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_WRITE_STATUS_S7_S0);
	nor_spi_write_byte(sr);
	nor_spi_write_nss(1);
}

/**
* @brief      	写状态寄存器S1
* @details		写状态寄存器S1
* @param[in]	状态寄存器S1
* @return		none
* @note			none
*/
static void sf_base_write_status_register_S15_S8(uint8_t sr)
{
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_WRITE_STATUS_S15_S8);
	nor_spi_write_byte(sr);
	nor_spi_write_nss(1);
}

/**
* @brief      	写状态寄存器S2
* @details		写状态寄存器S2
* @param[in]	状态寄存器S2
* @return		none
* @note			none
*/
static void sf_base_write_status_register_S23_S16(uint8_t sr)
{
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_WRITE_STATUS_S16_S23);
	nor_spi_write_byte(sr);
	nor_spi_write_nss(1);
}

/**
* @brief      	页擦除
* @details		页擦除
* @param[in]	addr	页地址
* @return		none
* @note			addr需要页对齐
*/
static void sf_base_page_erase(uint32_t addr)
{
	uint8_t cmd_buf[] =
	{
		SF_ERASE_PAGE,
#if NORFLASH_SUPPORT_4BYTE_ADDR
		addr >> 24,
#endif
		addr >> 16,
		addr >> 8,
		addr
	};
	nor_spi_write_nss(0);
	nor_spi_bulk_write(cmd_buf, sizeof(cmd_buf));
	nor_spi_write_nss(1);
}

/**
* @brief      	扇区擦除
* @details		扇区擦除
* @param[in]	addr	扇区地址
* @return		none
* @note			addr需要4K对齐
*/
static void sf_base_sector_erase(uint32_t addr)
{
	uint8_t cmd_buf[] =
	{
		SF_ERASE_SECTOR,
#if NORFLASH_SUPPORT_4BYTE_ADDR
		addr >> 24,
#endif
		addr >> 16,
		addr >> 8,
		addr
	};
	nor_spi_write_nss(0);
	nor_spi_bulk_write(cmd_buf, sizeof(cmd_buf));
	nor_spi_write_nss(1);
}

/**
* @brief      	32K块擦除
* @details		32K块擦除
* @param[in]	addr	块地址
* @return		none
* @note			addr需要32K对齐
*/
static void sf_base_32k_block_erase(uint32_t addr)
{
	uint8_t cmd_buf[] =
	{
		SF_ERASE_BLOCK_32K,
	#if NORFLASH_SUPPORT_4BYTE_ADDR
		addr >> 24,
	#endif
		addr >> 16,
		addr >> 8,
		addr
	};
	nor_spi_write_nss(0);
	nor_spi_bulk_write(cmd_buf, sizeof(cmd_buf));
	nor_spi_write_nss(1);
}

/**
* @brief      	64K块擦除
* @details		64K块擦除
* @param[in]	addr	块地址
* @return		none
* @note			addr需要64K对齐
*/
static void sf_base_64k_block_erase(uint32_t addr)
{
	uint8_t cmd_buf[] =
	{
		SF_ERASE_BLOCK_64K,
	#if NORFLASH_SUPPORT_4BYTE_ADDR
		addr >> 24,
	#endif
		addr >> 16,
		addr >> 8,
		addr
	};
	nor_spi_write_nss(0);
	nor_spi_bulk_write(cmd_buf, sizeof(cmd_buf));
	nor_spi_write_nss(1);
}

/**
* @brief      	全片擦除
* @details		全片擦除
* @param[in]	none
* @return		none
* @note			none
*/
static void sf_base_chip_erase(void)
{
	nor_spi_write_nss(0);
	nor_spi_write_byte(SF_ERASE_CHIP);
	nor_spi_write_nss(1);
}

/**
* @brief      	页编程
* @details		页编程
* @param[in]	addr	编程地址
* @param[in]	pdata	编程数据
* @param[in]	pdata	编程长度
* @return		none
* @note			数据不要超出当前页范围
*/
static void sf_base_page_program(uint32_t addr,uint8_t *pdata,uint32_t len)
{
	if(len==0)
	{
		return;
	}
	uint8_t cmd_buf[] =
	{
		SF_PAGE_PROGRAM,
#if NORFLASH_SUPPORT_4BYTE_ADDR
		addr >> 24,
#endif
		addr >> 16,
		addr >> 8,
		addr
	};
	nor_spi_write_nss(0);
	nor_spi_bulk_write(cmd_buf, sizeof(cmd_buf));
	nor_spi_bulk_write(pdata, len);
	nor_spi_write_nss(1);
}

static void sf_base_read(uint32_t addr,uint8_t *pbuf,uint32_t len)
{
	log_debug("%s()\r\n",__FUNCTION__);
	if(len==0)
	{
		return;
	}
	uint8_t cmd_buf[] =
	{
		SF_READ,
#if NORFLASH_SUPPORT_4BYTE_ADDR
		addr >> 24,
#endif
		addr >> 16,
		addr >> 8,
		addr
	};
	nor_spi_write_nss(0);
	nor_spi_bulk_write(cmd_buf, sizeof(cmd_buf));
	nor_spi_bulk_read(pbuf, len);
	nor_spi_write_nss(1);
}

static void sf_base_dread(uint32_t addr,uint8_t *pbuf,uint32_t len)
{
	log_debug("%s()\r\n",__FUNCTION__);
	if(len==0)
	{
		return;
	}
	uint8_t cmd_buf[] =
	{
		SF_DREAD,
#if NORFLASH_SUPPORT_4BYTE_ADDR
		addr >> 24,
#endif
		addr >> 16,
		addr >> 8,
		addr,
		0	//dummy
	};
	nor_spi_write_nss(0);
	nor_spi_bulk_write(cmd_buf, sizeof(cmd_buf));
	_spi_info.spi->CTL_f.SPI_WIDTH = 1;
	nor_spi_bulk_read(pbuf, len);
	_spi_info.spi->CTL_f.SPI_WIDTH = 0;
	nor_spi_write_nss(1);
}

/**
* @brief      	等待空闲
* @details		等待空闲
* @param[in]	none
* @return		none
* @note			none
*/
static void sf_wait_idle(void)
{
	uint8_t sr = 0;
	do
	{
		sr = sf_base_read_status_register_s7_s0();
	} while ((sr & 0x01) != 0);
}

/**
* @brief      	进入低功耗
* @details		进入低功耗
* @param[in]	none
* @return		none
* @note			none
*/
static void sf_power_down(void)
{
	sf_base_dp();
}

/**
* @brief      	退出低功耗
* @details		退出低功耗
* @param[in]	none
* @return		none
* @note			none
*/
static void sf_release_power_down(void)
{
	sf_base_rdp();
}

/**
* @brief      	读取ID
* @details		读取ID：Manufacturer ID,Memory Type ID,Capacity ID
* @param[in]	none
* @return		none
* @note			none
*/
static uint32_t sf_read_id(void)
{
	return sf_base_read_id();
}

/**
* @brief      	读状态寄存器S0和S1
* @details		读状态寄存器S0和S1
* @param[in]	none
* @return		状态寄存器[S1:S0]
* @note			none
*/
static uint16_t sf_read_sr(void)
{
	uint16_t sr = 0;
	sr = sf_base_read_status_register_s15_s8();
	sr <<= 8;
	sr |= sf_base_read_status_register_s7_s0();
	return sr;
}

/**
* @brief      	写状态寄存器S0和S1
* @details		写状态寄存器S0和S1
* @param[in]	sr	状态寄存器[S1:S0]
* @return		none
* @note			none
*/
static void sf_write_sr(uint16_t sr)
{
	sf_base_write_enable();
	sf_base_write_status_register_S7_S0(sr);
	sf_wait_idle();
	sf_base_write_enable();
	sf_base_write_status_register_S15_S8(sr >> 8);
	sf_wait_idle();
}

/**
* @brief      	flash 全片擦除
* @details		flash 全片擦除
* @param[in]	none
* @return		none
* @note			none
*/
static void sf_erase_chip(void)
{
	sf_base_write_enable();
	sf_base_chip_erase();
	sf_wait_idle();
}

/**
* @brief      	flash 区域擦除
* @details		flash 区域擦除
* @param[in]	addr	区域起始地址
* @param[in]	size	区域长度
* @return		none
* @note			none
*/
static void sf_erase_area(uint32_t addr,uint32_t size)
{
#if NORFLASH_SUPPORT_PAGE_ERASE > 0
	uint32_t start_sector = addr >> 8;
	uint32_t end_sector = (addr + size + SF_PAGE_SIZE - 1) >> 8;

	//addr对齐到256
	addr = start_sector << 8;

	//size扩展到256的整数倍
	size = (end_sector - start_sector) << 8;
#else
	uint32_t start_sector = addr >> 12;
	uint32_t end_sector = (addr + size + SF_SECTOR_SIZE - 1) >> 12;

	//addr对齐到4K
	addr = start_sector << 12;

	//size扩展到4K的整数倍
	size = (end_sector - start_sector) << 12;
#endif
	//目标区域擦除循环
	while(size > 0)
	{
		if(((addr & (SF_BLOCK_64K_SIZE-1)) == 0) && (size >= SF_BLOCK_64K_SIZE))	//满足64K块擦除
		{
			sf_base_write_enable();
			sf_base_64k_block_erase(addr);
			sf_wait_idle();
			addr += SF_BLOCK_64K_SIZE;
			size -= SF_BLOCK_64K_SIZE;
		}
		else if(((addr & (SF_BLOCK_32K_SIZE-1)) == 0) && (size >= SF_BLOCK_32K_SIZE))	//满足32K块擦除
		{
			sf_base_write_enable();
			sf_base_32k_block_erase(addr);
			sf_wait_idle();
			addr += SF_BLOCK_32K_SIZE;
			size -= SF_BLOCK_32K_SIZE;
		}
		else if(((addr & (SF_SECTOR_SIZE-1)) == 0) && (size >= SF_SECTOR_SIZE))	//满足4K扇区擦除
		{
			sf_base_write_enable();
			sf_base_sector_erase(addr);
			sf_wait_idle();
			addr += SF_SECTOR_SIZE;
			size -= SF_SECTOR_SIZE;
		}
		else	//page擦除
		{
			sf_base_write_enable();
			sf_base_page_erase(addr);
			sf_wait_idle();
			addr += SF_PAGE_SIZE;
			size -= SF_PAGE_SIZE;
		}
	}
}

/**
* @brief      	写数据
* @details		写数据
* @param[in]	addr	区域起始地址
* @param[in]	pbuf	待写入的数据
* @param[in]	len		数据长度
* @return		none
* @note			自动处理跨页写入
*/
static void sf_write_bytes(uint32_t addr,uint8_t *pbuf,uint32_t len)
{
	while(len > 0)
	{
		uint32_t max_num = 256 - (addr & 0xffUL);
		uint32_t write_num = len > max_num ? max_num : len;
		sf_base_write_enable();
		sf_base_page_program(addr,pbuf,write_num);
		sf_wait_idle();
		addr += write_num;
		pbuf += write_num;
		len -= write_num;
	}
}

/**
* @brief      	读数据
* @details		读数据
* @param[in]	addr	区域起始地址
* @param[in]	pbuf	数据缓冲区
* @param[in]	len		数据长度
* @return		none
* @note			none
*/
static void sf_read_bytes(uint32_t addr,uint8_t *pbuf,uint32_t len)
{
	if(len==0)
	{
		return;
	}
	if(_spi_info.flag_dual_io)
	{
		sf_base_dread(addr, pbuf, len);
	}
	else
	{
		sf_base_read(addr, pbuf, len);
	}
}

/**
* @brief      	flash初始化
* @details		flash初始化
* @param[in]	none
* @return		none
* @note			none
*/
static void sf_init(norflash_dev_platform_data_t *platform_data)
{
	//初始化spi
	nor_spi_init(platform_data);

#if NORFLASH_SUPPORT_4BYTE_ADDR > 0
	//进入4byte 地址模式
	sf_base_enter_4byte_addr_mode();
#endif
}

/**
* @brief      	flash 反初始化
* @details		flash 反初始化
* @param[in]	none
* @return		none
* @note			none
*/
static void sf_deinit(norflash_dev_platform_data_t *platform_data)
{
	nor_spi_deinit(platform_data);
}

static int32_t norflash_dev_online(const dev_node_t *node)
{
	return 1;
}

static int32_t norflash_dev_init(const dev_node_t *node, void *arg)
{
	norflash_dev_platform_data_t * platform_data = (norflash_dev_platform_data_t *)node->priv_data;
	sf_init(platform_data);
	return ENONE;
}

static int32_t norflash_dev_open(const char *name, device_t **device, void *arg)
{
	//分配device
	if(NULL == *device)
	{
		*device = device_hdl_malloc();
		if(NULL == *device)
		{
			log_debug("alloc dev handle failed.\r\n");
			return -ENOMEM;
		}
		brom_memset(*device,0,sizeof(device_t));
	}

	if(atomic_read(&(*device)->ref) == 0)	//设备未打开过
	{
		log_debug("first open norflash.\r\n");
		atomic_inc(&(*device)->ref);
		dev_node_t *pdev_node = dev_find_by_name(name);
		(*device)->ops = pdev_node->ops;
		(*device)->platform_data = (norflash_dev_platform_data_t *)pdev_node->priv_data;
	}
	return ENONE;
}

static int32_t norflash_read(device_t *device, void *buf, uint32_t len, uint32_t offset)
{
	norflash_dev_platform_data_t *platform_data = (norflash_dev_platform_data_t *)device->platform_data;
	if(offset >= platform_data->size)
	{
		return 0;
	}
	if((offset + len) > platform_data->size)
	{
		len = platform_data->size - offset;
	}
	offset += platform_data->start_addr;
	sf_read_bytes(offset,buf,len);
	return len;
}

static int32_t norflash_write(device_t *device, void *buf, uint32_t len, uint32_t offset)
{
	norflash_dev_platform_data_t *platform_data = (norflash_dev_platform_data_t *)device->platform_data;
	if(offset >= platform_data->size)
	{
		return 0;
	}
	if((offset + len) > platform_data->size)
	{
		len = platform_data->size - offset;
	}
	offset += platform_data->start_addr;
	sf_write_bytes(offset, buf, len);
	return len;
}

static int32_t norflash_bulk_read(device_t *device, void *buf, uint32_t len, uint32_t sector)
{
	sector *= 512;
	len *= 512;

	norflash_dev_platform_data_t *platform_data = (norflash_dev_platform_data_t *)device->platform_data;
	if(sector >= platform_data->size)
	{
		return 0;
	}
	if((sector + len) > platform_data->size)
	{
		len = platform_data->size - sector;
	}
	sector += platform_data->start_addr;

	sf_read_bytes(sector,buf,len);
	return len;
}

static int32_t norflash_bulk_write(device_t *device, void *buf, uint32_t len, uint32_t sector)
{
	sector *= 512;
	len *= 512;

	norflash_dev_platform_data_t *platform_data = (norflash_dev_platform_data_t *)device->platform_data;
	if(sector >= platform_data->size)
	{
		return 0;
	}
	if((sector + len) > platform_data->size)
	{
		len = platform_data->size - sector;
	}
	sector += platform_data->start_addr;

	sf_write_bytes(sector,buf,len);
	return len;
}

static int32_t norflash_dev_ioctl(device_t *device, uint32_t cmd, uint32_t arg)
{
	int32_t ret = ENONE;
	switch (cmd)
	{
		case IOCTL_GET_STATUS:
		{
			*((uint32_t *)arg) = 1;
		}break;
		case IOCTL_GET_ID:
		{
			*((uint32_t *)arg) = sf_read_id();
		}break;
		case IOCTL_GET_CAPACITY:
		{
			*((uint32_t *)arg) = ((norflash_dev_platform_data_t *)device->platform_data)->size;
		}break;
		case IOCTL_GET_BLOCK_SIZE:
		{
			*((uint32_t *)arg) = 512;
		}break;
		case IOCTL_ERASE_AREA:
		{
			uint32_t *param = (uint32_t *)arg;
			sf_erase_area(param[0],param[1]);
		}break;
		case IOCTL_ERASE_CHIP:
		{
			sf_erase_chip();
		}break;
		case IOCTL_FLUSH:break;
		case IOCTL_CMD_RESUME:break;
		case IOCTL_CMD_SUSPEND:	break;
		case IOCTL_GET_PART_INFO:break;
		case IOCTL_SET_POWER_DOWN:
		{
			sf_power_down();
		}break;
		case IOCTL_RELEASE_POWER_DOWN:
		{
			sf_release_power_down();
		}break;
		default:
		{
			ret = -EINVAL;
		}break;
	}
	return ret;
}

static int32_t norflash_dev_close(device_t *device)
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

const device_operations_t norflash_ops =
{
	.online		=	norflash_dev_online,
	.init		=	norflash_dev_init,
	.open		=	norflash_dev_open,
	.read		=	norflash_read,
	.write		=	norflash_write,
	.bulk_read	=	norflash_bulk_read,
	.bulk_write	=	norflash_bulk_write,
	.seek		=	NULL,
	.ioctl		=	norflash_dev_ioctl,
	.close		=	norflash_dev_close
};

