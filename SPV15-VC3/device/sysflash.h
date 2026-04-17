#ifndef __SYSFLASH_H__
#define	__SYSFLASH_H__

#include "kss.h"
#include "device.h"
#include "spi_param.h"

typedef struct
{
	uint32_t chx : 1;
	uint32_t baud_div : 7;
	uint32_t addr_4byte : 1;
	uint32_t reset_time : 23;
}sysflash_dev_platform_data_t;
extern const device_operations_t sysflash_ops;

#endif
