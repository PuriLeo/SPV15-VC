#ifndef __VFS_RESOURCE_H__
#define	__VFS_RESOURCE_H__

#include "kss.h"
#include "vfs.h"

void vfs_resource_init(void);
imount_t *vfs_hdl_malloc(void);
imount_t *vfs_fhdl_free(imount_t *phdl);

#endif
