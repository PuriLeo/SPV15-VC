#ifndef __DEVICE_RESOURCE_H__
#define	__DEVICE_RESOURCE_H__

#include "kss.h"
#include "device.h"

void device_resource_init(void);
device_t *device_hdl_malloc(void);
device_t *device_hdl_free(device_t *phdl);

#endif