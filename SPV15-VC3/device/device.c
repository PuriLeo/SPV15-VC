#include "device.h"
#include "device_resource.h"
#include "typedef.h"
#include "sysflash.h"
#include "norflash.h"
#include "string.h"

#include "errno-base.h"

#define LOG_TAG_CONST       DEV
#define LOG_TAG             "[DEV]"
#include "log.h"
#include "app_config.h"

extern const dev_node_t device_table[];
extern const uint32_t device_list_count;

int32_t devices_init(void)
{
	device_resource_init();
	for(uint32_t i=0;i<device_list_count;i++)
	{
		dev_node_t *dev_node = (dev_node_t *)(device_table + i);
		dev_node->ops->init(dev_node,NULL);
	}
	return ENONE;
}

dev_node_t *dev_find_by_name(const char *name)
{
	for(uint32_t i=0;i<device_list_count;i++)
	{
		dev_node_t *dev_node = (dev_node_t *)(device_table + i);
		if(strcmp(name,dev_node->name) == 0)
		{
			log_debug("device_table i:%d\r\n",i);
			return dev_node;
		}
	}
	log_debug("can't find \"%s\".\r\n",name);
	return NULL;
}

int32_t dev_online(const char *name)
{
	dev_node_t *dev_node = dev_find_by_name(name);
	if(dev_node)
	{
		return dev_node->ops->online(dev_node);
	}
	return -E_DEV_NOT_FIND;
}

device_t *dev_open(const char *name, void *arg)
{
	dev_node_t *dev_node = dev_find_by_name(name);
	if(dev_node)
	{
		device_t *dev = NULL;
		int32_t err = dev_node->ops->open(name,&dev,arg);
		if(err != ENONE)
		{
			log_debug("open \"%s\" failed:%d.\r\n",name,err);
		}
		return err != ENONE ? NULL : dev;
	}
	return NULL;
}

int32_t dev_ioctl(void *device, int32_t cmd, uint32_t arg)
{
	if(!device)
	{
		return -E_DEV_NOT_FIND;
	}
	device_t *dev = (device_t *)device;
	if(dev->ref.counter == 0)
	{
		return -E_DEV_ALLOFF;
	}
	return dev->ops->ioctl(dev,cmd,arg);
}

int32_t dev_close(void *device)
{
	if(!device)
	{
		return -E_DEV_NOT_FIND;
	}
	device_t *dev = (device_t *)device;
	return dev->ops->close(dev);
}

int32_t dev_byte_read(void *device, void *buf, uint32_t offset, uint32_t len)
{
	if(!device)
	{
		return -E_DEV_NOT_FIND;
	}
	device_t *dev = (device_t *)device;
	if(dev->ref.counter == 0)
	{
		return -E_DEV_ALLOFF;
	}
	return dev->ops->read(dev,buf,len,offset);
}

int32_t dev_byte_write(void *device, void *buf, uint32_t offset, uint32_t len)
{
	if(!device)
	{
		return -E_DEV_NOT_FIND;
	}
	device_t *dev = (device_t *)device;
	if(dev->ref.counter == 0)
	{
		return -E_DEV_ALLOFF;
	}
	return dev->ops->write(dev,buf,len,offset);
}

int32_t dev_bulk_read(void *device, void *buf, uint32_t sector, uint32_t sector_num)
{
	if(!device)
	{
		return -E_DEV_NOT_FIND;
	}
	device_t *dev = (device_t *)device;
	if(dev->ref.counter == 0)
	{
		return -E_DEV_ALLOFF;
	}
	return dev->ops->bulk_read(dev,buf,sector_num,sector);
}

int32_t dev_bulk_write(void *device, void *buf, uint32_t sector, uint32_t sector_num)
{
	if(!device)
	{
		return -E_DEV_NOT_FIND;
	}
	device_t *dev = (device_t *)device;
	if(dev->ref.counter == 0)
	{
		return -E_DEV_ALLOFF;
	}
	return dev->ops->bulk_write(dev,buf,sector_num,sector);
}
