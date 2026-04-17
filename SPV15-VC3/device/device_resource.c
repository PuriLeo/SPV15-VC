#include "device_resource.h"
#include "typedef.h"

#define LOG_TAG_CONST       VFS
#define LOG_TAG             "[vfs]"
#include "log.h"
#include "app_config.h"

#define	DEVICE_MAX_HDL		(4)	//0~8

typedef struct _device_hdl
{
    device_t hdl[DEVICE_MAX_HDL];
    uint8_t flag;
} device_hdl_t;

static device_hdl_t device_hdl;

void device_resource_init(void)
{
	brom_memset(&device_hdl, 0, sizeof(device_hdl_t));
}

device_t *device_hdl_malloc(void)
{
	for (uint8_t i = 0; i < DEVICE_MAX_HDL; i++)
	{
		if (0 == (BIT(i) & device_hdl.flag))
		{
			device_hdl.flag |= BIT(i);
			brom_memset(&device_hdl.hdl[i], 0, sizeof(device_t));
			return &device_hdl.hdl[i];
		}
	}
	log_error("no null device hdl\r\n");
	return NULL;
}

device_t *device_hdl_free(device_t *phdl)
{
    for (uint8_t i = 0; i < DEVICE_MAX_HDL; i++)
    {
        if (phdl == &device_hdl.hdl[i])
        {
        	device_hdl.flag &= ~BIT(i);
            return NULL;
        }
    }
    return phdl;
}
