#include "vfs_resource.h"
#include "typedef.h"

#define LOG_TAG_CONST       VFS
#define LOG_TAG             "[vfs]"
#include "log.h"
#include "app_config.h"

#define	VFS_MAX_HDL		(4)	//0~8

typedef struct _vfs_hdl
{
    imount_t hdl[VFS_MAX_HDL];
    uint8_t flag;
} vfs_hdl_t;

static vfs_hdl_t vfs_hdl;

void vfs_resource_init(void)
{
	brom_memset(&vfs_hdl, 0, sizeof(vfs_hdl_t));
}

imount_t *vfs_hdl_malloc(void)
{
	for (uint8_t i = 0; i < VFS_MAX_HDL; i++)
	{
		if (0 == (BIT(i) & vfs_hdl.flag))
		{
			vfs_hdl.flag |= BIT(i);
			brom_memset(&vfs_hdl.hdl[i], 0, sizeof(imount_t));
			return &vfs_hdl.hdl[i];
		}
	}
	log_error("no null vfs hdl\r\n");
	return NULL;
}

imount_t *vfs_fhdl_free(imount_t *phdl)
{
    for (uint8_t i = 0; i < VFS_MAX_HDL; i++)
    {
        if (phdl == &vfs_hdl.hdl[i])
        {
            vfs_hdl.flag &= ~BIT(i);
            return NULL;
        }
    }
    return phdl;
}
