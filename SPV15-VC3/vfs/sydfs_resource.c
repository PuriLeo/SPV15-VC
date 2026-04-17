#include "sydfs_resource.h"
#include "sydfs.h"

#define LOG_TAG_CONST       VFS
#define LOG_TAG             "[sydfs]"
#include "log.h"
#include "app_config.h"

_SYDF_FILE_HDL sydf_file_hdl;
_SYDF_FS_HDL sydf_fs_hdl;

void sydf_resource_init(void)
{
	brom_memset(&sydf_file_hdl, 0, sizeof(_SYDF_FILE_HDL));
}

SYDFILE *sydf_fhdl_malloc(void)
{
	/* log_info("sydf hdl : 0x%x\n", sydf_file_hdl.flag); */
	for (uint8_t i = 0; i < SYDF_MAX_FILE_HDL; i++)
	{
		if (0 == (BIT(i) & sydf_file_hdl.flag))
		{
			sydf_file_hdl.flag |= BIT(i);
			return &sydf_file_hdl.file[i];
		}
	}
	log_error(" err no null file\n");
	return (void *) NULL;
}

SYDFILE *sydf_fhdl_free(SYDFILE *pfile)
{
	for (uint8_t i = 0; i < SYDF_MAX_FILE_HDL; i++)
	{
		/* log_info("sydf free file : 0x%x 0x%x\n", (u32)pfile, (u32)&sydf_file_hdl.file[i]); */
		if (pfile == &sydf_file_hdl.file[i])
		{
			/* log_info("free file: 0x%x\n", i); */
			sydf_file_hdl.flag &= ~BIT(i);
			return (void *) NULL;
		}
	}
	return pfile;
}

SYDFS *sydf_fshdl_malloc(void)
{
	for (uint8_t i = 0; i < SYDF_MAX_FS_HDL; i++)
	{
		if (0 == (BIT(i) & sydf_fs_hdl.flag))
		{
			sydf_fs_hdl.flag |= BIT(i);
			return &sydf_fs_hdl.fs[i];
		}
	}
	log_error(" err no null file\n");
	return (void *) NULL;
}

SYDFS *sydf_fshdl_free(SYDFS *pfs)
{
	for (uint8_t i = 0; i < SYDF_MAX_FS_HDL; i++)
	{
		/* log_info("sydf free fs : 0x%x 0x%x\n", (u32)pfs, (u32)&sydf_fs_hdl.fs[i]); */
		if (pfs == &sydf_fs_hdl.fs[i])
		{
			/* log_info("free fs: 0x%x\n", i); */
			sydf_fs_hdl.flag &= ~BIT(i);
			return (void *) NULL;
		}
	}
	return pfs;
}
