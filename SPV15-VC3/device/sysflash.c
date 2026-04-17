#include "kss.h"
#include "device_resource.h"
#include "sysflash.h"
#include "norflash.h"
#include "ioctl_cmds.h"
#include "errno-base.h"

#define LOG_TAG_CONST       DEV
#define LOG_TAG             "[sysflash]"
#include "log.h"
#include "app_config.h"

#define	SF_SECTOR_SIZE		(4*1024)	//flash sector size
#define	SF_BLOCK_32K_SIZE	(32*1024)	//flash half block szie
#define	SF_BLOCK_64K_SIZE	(64*1024)	//flash block size

//#define	FLASH_OP_TIMEOUT	(80*1000*20)	//20ms

static sysflash_dev_platform_data_t sysflash_dev_platform_data_instance =
{
	.chx = Spi_Ch0,		//使用SPI0还是SPI1操作flash
	.baud_div = Spi_Baud_24M,	//SPI SCK的速度
	.addr_4byte = 0,	//访问超过16MByte的flash，需要使用4字节地址模式
	.reset_time = 160 * 1000 * 15	//flash复位到可以正常工作的等待时间
};

static void sfc_erase_area(device_t *device,uint32_t addr,uint32_t size)
{
	uint32_t start_sector = addr >> 12;
	uint32_t end_sector = (addr + size + SF_SECTOR_SIZE - 1) >> 12;

	addr = start_sector << 12;
	size = (end_sector - start_sector) << 12;

	while(size > 0)
	{
		//4K erase
		brom_flash_sector_erase(device->platform_data,addr,0);
		addr += SF_SECTOR_SIZE;
		size -= SF_SECTOR_SIZE;
	}
}

static void sfc_write_bytes(device_t *device,uint32_t addr,uint8_t *pbuf,uint32_t len)
{
	while(len > 0)
	{
		uint32_t max_num = 256 - (addr & 0xffUL);
		uint32_t write_num = len > max_num ? max_num : len;
		brom_flash_page_program(device->platform_data,addr,pbuf,write_num,0);
		addr += write_num;
		pbuf += write_num;
		len -= write_num;
	}
}

static int32_t sysflash_dev_online(const dev_node_t *node)
{
	return 1;
}

static int32_t sysflash_dev_init(const dev_node_t *node, void *arg)
{
	if(((sysflash_dev_platform_data_t *)node->priv_data)->chx == Spi_Ch0)
	{
		log_info("sysflash use spi0.");
	}
	else
	{
		log_info("sysflash use spi1.");
	}
	return ENONE;
}

static int32_t sysflash_dev_open(const char *name, device_t **device, void *arg)
{
	//分配device
	if(NULL == *device)
	{
		*device = device_hdl_malloc();
		if(NULL == *device)
		{
			log_error("alloc dev handle failed.");
			return -ENOMEM;
		}
		brom_memset(*device,0,sizeof(device_t));
	}

	if(atomic_read(&(*device)->ref) == 0)	//设备未打开过
	{
		log_debug("first open sysflash.");
		atomic_inc(&(*device)->ref);
		dev_node_t *pdev_node = dev_find_by_name(name);
		(*device)->ops = pdev_node->ops;
		//将设备平台数据保存到实例中，BROM flash相关API运行时，要求数据全在RAM中。
		brom_memcpy(&sysflash_dev_platform_data_instance,pdev_node->priv_data,sizeof(sysflash_dev_platform_data_t));
		(*device)->platform_data = &sysflash_dev_platform_data_instance;
	}
	return ENONE;
}

static int32_t sysflash_read(device_t *device, void *buf, uint32_t len, uint32_t offset)
{
	//log_debug("sysflash read:addr=0x%X,size=%d",offset,len);
	brom_memcpy(buf,(void *)NORC_CODE_UNCACHE_SINGLE(offset),len);
	return len;
}

static int32_t sysflash_write(device_t *device, void *buf, uint32_t len, uint32_t offset)
{
	//log_debug("sysflash write:addr=0x%X,size=%d",offset,len);
	sfc_write_bytes(device,offset,buf,len);
	return len;
}

static int32_t sysflash_dev_ioctl(device_t *device, uint32_t cmd, uint32_t arg)
{
	int32_t ret = ENONE;
	switch (cmd)
	{
		case IOCTL_GET_STATUS:
		{
			*((uint32_t *)arg) = 1;
		}break;
		case IOCTL_ERASE_AREA:
		{
			uint32_t *param = (uint32_t *)arg;
			log_debug("sysflash erase:addr=0x%X,size=%d",param[0],param[1]);
			sfc_erase_area(device,param[0],param[1]);
		}break;
		default:
		{
			ret = -EINVAL;
		}break;
	}
	return ret;
}

static int32_t sysflash_dev_close(device_t *device)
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

const device_operations_t sysflash_ops =
{
	.online = sysflash_dev_online,
	.init = sysflash_dev_init,
	.open = sysflash_dev_open,
	.read = sysflash_read,
	.write = sysflash_write,
	.bulk_read = NULL,
	.bulk_write = NULL,
	.seek = NULL,
	.ioctl = sysflash_dev_ioctl,
	.close = sysflash_dev_close
};
