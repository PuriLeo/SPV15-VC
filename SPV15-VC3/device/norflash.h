#ifndef __NORFLASH_H__
#define	__NORFLASH_H__

#include "kss.h"
#include "device.h"

typedef struct
{
	uint8_t chx : 1;
	uint8_t baud : 3;
	uint8_t flag_3_wire : 1;
	uint8_t flag_dual_io : 1;
	uint8_t nss_pin_num;
	uint8_t sck_pin_num;
	uint8_t mosi_pin_num;
	uint8_t miso_pin_num;
	uint8_t nss_pin_mfp;
	uint8_t sck_pin_mfp;
	uint8_t mosi_pin_mfp;
	uint8_t miso_pin_mfp;
}spi_platform_data_t;

typedef struct
{
	spi_platform_data_t spi_data;
	uint32_t start_addr;
	uint32_t size;
}norflash_dev_platform_data_t;


extern const device_operations_t norflash_ops;

#endif
