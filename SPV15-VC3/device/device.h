#ifndef __DEVICE_H__
#define	__DEVICE_H__

#include "kss.h"
#include "atomic.h"
#include "ioctl_cmds.h"

#define __SFC_NANE  		"sfc"
#define __EXT_FLASH_NANE  	"ext_flsh"
#define __SDC_SPI_NANE  	"sdc_spi"

typedef struct _dev_node
{
	const char *name;
	const struct _device_operations *ops;
	void *priv_data;
}dev_node_t;

typedef struct _device
{
	atomic_t ref;
	void *private_data;
	const struct _device_operations *ops;
	void *platform_data;
	void *driver_data;
}device_t;

typedef struct _device_operations
{
    int32_t (*online)(const dev_node_t *node);
    int32_t (*init)(const dev_node_t *node, void *);
    int32_t (*open)(const char *name, device_t **device, void *arg);
    int32_t (*read)(device_t *device, void *buf, uint32_t len, uint32_t offset);
    int32_t (*write)(device_t *device, void *buf, uint32_t len, uint32_t offset);
    int32_t (*bulk_read)(device_t *device, void *buf, uint32_t len, uint32_t sector);
    int32_t (*bulk_write)(device_t *device, void *buf, uint32_t len, uint32_t sector);
    int32_t (*seek)(device_t *device, uint32_t offset, int32_t orig);
    int32_t (*ioctl)(device_t *device, uint32_t cmd, uint32_t arg);
    int32_t (*close)(device_t *device);
}device_operations_t;

int32_t devices_init(void);
dev_node_t *dev_find_by_name(const char *name);
int32_t dev_online(const char *name);
device_t *dev_open(const char *name, void *arg);
int32_t dev_ioctl(void *device, int32_t cmd, uint32_t arg);
int32_t dev_close(void *device);
int32_t dev_byte_read(void *device, void *buf, uint32_t offset, uint32_t len);
int32_t dev_byte_write(void *device, void *buf, uint32_t offset, uint32_t len);
int32_t dev_bulk_read(void *device, void *buf, uint32_t sector, uint32_t sector_num);
int32_t dev_bulk_write(void *device, void *buf, uint32_t sector, uint32_t sector_num);

#endif
