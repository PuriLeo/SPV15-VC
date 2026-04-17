#ifndef __SYDFS_RESOURCE_H__
#define	__SYDFS_RESOURCE_H__

#include "kss.h"
#include "sydfs.h"

#define  SYDF_MAX_FILE_HDL	(4) //0~8

typedef struct _sydf_file_hdl
{
    SYDFILE file[SYDF_MAX_FILE_HDL];
    uint8_t flag;
} _SYDF_FILE_HDL;

#define  SYDF_MAX_FS_HDL	(2)	//0~8
typedef struct _sydf_fs_hdl
{
    SYDFS fs[SYDF_MAX_FS_HDL];
    uint8_t flag;
} _SYDF_FS_HDL;

void sydf_resource_init(void);
SYDFILE *sydf_fhdl_malloc(void);
SYDFILE *sydf_fhdl_free(SYDFILE *pfile);
SYDFS *sydf_fshdl_malloc(void);
SYDFS *sydf_fshdl_free(SYDFS *pfs);

#endif
