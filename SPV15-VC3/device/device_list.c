#include "device.h"
#include "norflash.h"
#include "sysflash.h"
#include "sdc_spi.h"
#include "spi_param.h"
#include "app_config.h"

static const sysflash_dev_platform_data_t sysflash_dev_platform_data =
{
	.chx = Spi_Ch0,	//如果系统flash接在GPIO00~GPIO03上，则只能选Spi_Ch0！！！
};

#if EXT_FLASH_EN > 0
static const norflash_dev_platform_data_t norflash_dev_platform_data =
{
	.spi_data =
	{
		.chx = Spi_Ch1,
		.baud = Spi_Baud_12M,
		.flag_3_wire = 1,
		.flag_dual_io = 0,
		.nss_pin_num = GPIO_Pin_24,
		.sck_pin_num = GPIO_Pin_16,
		.mosi_pin_num = GPIO_Pin_04,
		.miso_pin_num = GPIO_Pin_None,
		.nss_pin_mfp = 0,
		.sck_pin_mfp = GPIO_Pin_16_MFP_SPI1_SCK,
		.mosi_pin_mfp = GPIO_Pin_04_MFP_SPI1_MOSI,
		.miso_pin_mfp = 0
	},
	.start_addr = 0,
	.size = 16 * 1024 * 1024,	//16M byte
};
#endif
#if SPI_SDC_EN > 0
static const spisdc_dev_platform_data_t spi_dev_platform_data =
{
	.spi_data =
	{
		.chx = Spi_Ch1,
		.baud = 0,
		.flag_3_wire = 0,
		.flag_dual_io = 0,

		.nss_pin_num = GPIO_Pin_17,
		.sck_pin_num = GPIO_Pin_16,
		.mosi_pin_num = GPIO_Pin_18,
		.miso_pin_num = GPIO_Pin_09,

		.nss_pin_mfp = GPIO_Pin_17_MFP_SPI1_NSS,
		.sck_pin_mfp = GPIO_Pin_16_MFP_SPI1_SCK,
		.mosi_pin_mfp = GPIO_Pin_18_MFP_SPI1_MOSI,
		.miso_pin_mfp = GPIO_Pin_09_MFP_SPI1_MISO
	},
//	.start_addr = 0,
//	.size = 16 * 1024 * 1024,	//16M byte
};
#endif
const dev_node_t device_table[] =
{
	{.name = __SFC_NANE, .ops = &sysflash_ops, .priv_data = (void *)&sysflash_dev_platform_data},
#if EXT_FLASH_EN > 0
	{.name = __EXT_FLASH_NANE, .ops = &norflash_ops, .priv_data = (void *)&norflash_dev_platform_data},
#endif
#if SPI_SDC_EN > 0
	{.name = __SDC_SPI_NANE, .ops = &sdcspi_ops, .priv_data = (void *)&spi_dev_platform_data},
#endif
};

const uint32_t device_list_count = ARRAY_LEN(device_table);
