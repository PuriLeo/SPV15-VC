/**
* @file  		spi_sdc.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2025-05-15 09:32
* @version     	V0.0
* @copyright    Copyright (c) 2017-2025  SpaceTouch Inc.
*/
#ifndef DEVICE_SDC_SPI_H_
#define DEVICE_SDC_SPI_H_

#include "norflash.h"

typedef enum
{
	EC_NONE = 0,
	EC_RSP_TIMEOUT = -1,
	EC_RSP_ERROR = -2,
	EC_INIT_TIMEOUT = -3,
	EC_INIT_FAIL = -4,
	EC_TOKEN_TIMEOUT = -5,
	EC_DATA_READ_CRC = -6,
	EC_DATA_WRITE_TIMEOUT = -7,
	EC_DATA_WRITE_CRC = -8,
	EC_DATA_WRITE_INNER = -9,
	EC_DATA_WRITE_UNKNOW = -10,
	EC_ERASE_TIMEOUT = -11,
}spi_sd_ec_t;



typedef struct
{
	uint32_t flag_hc_card;
	uint8_t csd[16] __attribute__((aligned(4)));
	uint8_t cid[16] __attribute__((aligned(4)));
}sdcard_info_t;





typedef struct
{
	spi_platform_data_t spi_data;
	sdcard_info_t sdcard_info;
}spisdc_dev_platform_data_t;

extern const device_operations_t sdcspi_ops;

#endif /* DEVICE_SDC_SPI_H_ */
