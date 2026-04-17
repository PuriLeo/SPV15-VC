#include "vfs.h"
#include "msg.h"
#include "device.h"
#include "device_mge.h"

#include "errno-base.h"

#define LOG_TAG_CONST       VFS
#define LOG_TAG             "[dev_app]"
#include "log.h"

const char *device_name[MAX_DEVICE] = {
    NULL,               //只读内置flash，用于读取资源文件
    __SFC_NANE,         //可读写内置flash，用于挂载norfs或访问虚拟设备
#if EXT_FLASH_EN
    __EXT_FLASH_NANE,   //可读写外挂flash
#endif

#if SPI_SDC_EN
	__SDC_SPI_NANE
#endif
};

typedef struct __device_mge_t
{
	void *p_device;
	uint8_t device_used_cnt;
} device_mge_t;
static device_mge_t device_mge[MAX_DEVICE];

/*----------------------------------------------------------------------------*/
/**@brief  设备文件文件句柄申请接口
   @param  device_id:需要打开的设备号,如 INNER_FLASH_RO
   @return 失败: NULL
           成功: 返回设备挂载的文件系统句柄
   @note
*/
/*----------------------------------------------------------------------------*/
void *device_open(uint8_t device_id)
{
	if (device_id >= MAX_DEVICE)
	{
		return NULL;
	}

	/* log_info("001"); */

	if (INNER_FLASH_RO == device_id)
	{
		return NULL;
	}

	device_mge[device_id].p_device = dev_open((void *)device_name[device_id], 0);
	if (NULL == device_mge[device_id].p_device)
	{
		log_info("open \"%s\" failed!\r\n",device_name[device_id]);
		return NULL;
	}
	device_mge[device_id].device_used_cnt++;

	/* log_info("dev:%d open cnt:%d\n",  device_id, device_mge[device_id].device_used_cnt); */

	return device_mge[device_id].p_device;
}

/*----------------------------------------------------------------------------*/
/**@brief  设备文件文件句柄释放接口
   @param  device_id:需要打开的设备号,如 INNER_FLASH_RO
   @return 设备已被关闭: 0
           设备关闭成功: 1
   @note
*/
/*----------------------------------------------------------------------------*/
uint32_t device_close(uint8_t device_id)
{
	if ((device_id >= MAX_DEVICE) || (0 == device_mge[device_id].device_used_cnt))
	{
		return 0;
	}

	/* log_info("00b"); */
	if (INNER_FLASH_RO == device_id)
	{
		return 0;
	}

	uint32_t res = 0;

	device_mge[device_id].device_used_cnt--;
	if (0 == device_mge[device_id].device_used_cnt)
	{
		uint32_t retry = 20;
		do
		{
			res = dev_close(device_mge[device_id].p_device);
			if (0 == res)
			{
				device_mge[device_id].p_device = NULL;
			}
			retry--;
		}while (res && (0 != retry));
	}
	if(0 != res)
	{
		log_info("close_device FAIL\n");
		return 0;
	}

	/* log_info("dev:%d close cnt:%d\n",  device_id, device_mge[device_id].device_used_cnt); */

	return 1;
}

void *device_obj(uint32_t index)
{
	if ((index > MAX_DEVICE) || (INNER_FLASH_RO == index))
	{
		return 0;
	}

	return device_mge[index].p_device;
}

uint32_t device_status(uint32_t index, uint8_t mode)
{
	if (index > MAX_DEVICE)
	{
		return E_IDEV_ILL;
	}
	if (INNER_FLASH_RO == index)
	{
		return 0;
	}
	uint8_t lost = 0;
	if (!dev_online((void *)&device_name[index][0]))
	{
		log_info("Ask device:%d is't online ", index);
		if (0 != mode)
		{
			device_close(index);
			lost = 1;
		}
	}
	else
	{
		log_info("device:%d status is ok\n", index);
		return 0;
	}
	uint8_t bres = dev_online(&device_name[index][0]);
	if (bres)
	{
		if (lost)
		{
			return E_DEV_LOST;
		}
		else
		{
			return 0;
		}
	}
	else
	{
		return E_DEV_OFFLINE;
	}
}

uint32_t device_online(void)
{
	uint32_t online = 0;
	for (uint32_t i = 0; i < MAX_DEVICE; i++)
	{
		if (INNER_FLASH_RO == i)
		{
			online |= BIT(i);
			continue;
		}
		if (E_DEV_OFFLINE != device_status(i, 1))
		{
			online |= BIT(i);
		}
	}
	return online;
}
