#include "vfs.h"
#include "string.h"
#include "typedef.h"

#include "errno-base.h"

#define LOG_TAG_CONST       VFS
#define LOG_TAG             "[vfs]"
#include "log.h"
#include "app_config.h"

//支持播放的文件名后缀
const char music_postfix[MUSIC_POSTFIX_NUM][4]=
{
		"MP3",
		"S1A",
		"SMD",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"IMA",//adpcm
		"SLK",//silk
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"VBS",//vorbis
		"",
		"",
		"",
		"",
		"",
		"",
		"GIF",

};

extern const vfs_operations_t sydf_vfs_ops;
extern const vfs_operations_t sdcpfat_vfs_ops;

static const vfs_operations_t *vfs_ops_table[] =
{
	&sydf_vfs_ops,
#if SPI_SDC_EN==1
	&sdcpfat_vfs_ops,
#endif
};

void vfs_init(void)
{
	log_debug("vfs_resource_init...\n");
	vfs_resource_init();
	log_debug("vfs_resource_init\n");
	vfs_operations_t *ops;
	for(uint32_t i=0;i<ARRAY_LEN(vfs_ops_table);i++)
	{
		ops = (vfs_operations_t *)vfs_ops_table[i];
		if(NULL != ops->init)
		{
			log_info("ops_init!!!\n");
			ops->init();
		}
	}
}

void *vfs_type_name(void *p_vfs)
{
	if(NULL == p_vfs)
	{
		return NULL;
	}
	log_debug("p_vfs 0x%x", (uint32_t)p_vfs);
	imount_t *pvfs = p_vfs;
	vfs_operations_t *ops = pvfs->ops;
	log_debug("ops 0x%x", (uint32_t)ops);
	if(NULL == ops)
	{
		return NULL;
	}
	return (void *)ops->fs_type;
}

int32_t vfs_mount(void **ppvfs, void *device, void *type)
{
	if((void *)NULL == *ppvfs)
	{
		*ppvfs = vfs_hdl_malloc();
		if ((void *)NULL == *ppvfs)
		{
			return -E_NO_VFS;
		}
	}

	imount_t *pvfs = *ppvfs;
	vfs_operations_t *ops;
	for(uint32_t i=0;i<ARRAY_LEN(vfs_ops_table);i++)
	{
		ops = (vfs_operations_t *)vfs_ops_table[i];
		if(NULL != ops->mount)
		{
			if(NULL != type)
			{
				if(0 != strcmp(ops->fs_type, type))
				{
					continue;
				}
			}
			else
			{
				if(0 == strcmp(ops->fs_type, "norfs"))
				{
					continue;
				}
			}

			log_info("found \"%s\"\r\n",ops->fs_type);

			if(0 == ops->mount(&(pvfs->pfs), device))
			{
				log_info("mount \"%s\" success\r\n",ops->fs_type);
				pvfs->ops = ops;
				return ENONE;
			}
			else
			{
				log_info("mount \"%s\" failed\r\n",ops->fs_type);
				if(NULL != ops->close_fs)
				{
					ops->close_fs(&(pvfs->pfs));
				}
			}
		}
	}
	*ppvfs = vfs_fhdl_free(*ppvfs);
	return -E_NO_FS;
}

int32_t vfs_openbypath(void *pvfs, void **ppvfile, const char *path)
{
	if((void *)NULL == *ppvfile)
	{
		*ppvfile = vfs_hdl_malloc();
		if((void *)NULL == *ppvfile)
		{
			return -E_NO_VFS;
		}
	}

	int32_t err;

	vfs_operations_t *ops;
	imount_t *p_vfs = pvfs;
	imount_t *p_vfile = *ppvfile;
	if((void *)NULL == p_vfs)
	{
		err = -E_VFS_HDL;
		goto __vfs_openbypath;
	}
    p_vfile->ops = p_vfs->ops;
    ops = p_vfs->ops;

	if(NULL != ops->openbypath)
	{
		err = ops->openbypath(p_vfs->pfs, &p_vfile->pfile, path);
		/* if (0 != err)	*/
		/* { */
		/* *ppvfile = vfs_fhdl_free(*ppvfile); */
		/* } */
		/* return err; */
	}
	else
	{
		err = -E_VFS_OPS;
	}
__vfs_openbypath:
	if(ENONE != err)
	{
		vfs_file_close(ppvfile);
	}
	return err;
}

int32_t vfs_openbyindex(void *pvfs, void **ppvfile, uint32_t index)
{
	if((void *)NULL == *ppvfile)
	{
		*ppvfile = vfs_hdl_malloc();
		if((void *)NULL == *ppvfile)
		{
			return -E_NO_VFS;
		}
	}

	int32_t err;
	vfs_operations_t *ops;
	imount_t *p_vfs = pvfs;
	imount_t *p_vfile = *ppvfile;
	if((void *)NULL == p_vfs)
	{
		err = -E_VFS_HDL;
		goto __vfs_openbyindex;
	}
	p_vfile->ops = p_vfs->ops;
	ops = p_vfs->ops;

	if(NULL != ops->openbyindex)
	{
		err = ops->openbyindex(p_vfs->pfs, &p_vfile->pfile, index);
	}
	else
	{
		err = -E_VFS_OPS;
	}
__vfs_openbyindex:
	if(ENONE != err)
	{
		vfs_file_close(ppvfile);
	}
    return err;
}

int32_t vfs_openbyfile(void *pcvfile, void **ppvfile, void *ext_name)
{
	if((void *)NULL == *ppvfile)
	{
		*ppvfile = vfs_hdl_malloc();
		if((void *)NULL == *ppvfile)
		{
			return -E_NO_VFS;
		}
	}

	int32_t err;
	vfs_operations_t *ops;

	imount_t *p_cvfile = pcvfile;
	imount_t *p_vfile = *ppvfile;
	if((void *)NULL == p_cvfile)
	{
		err = -E_VFS_HDL;
		goto __vfs_openbyfile;
	}
	p_vfile->ops = p_cvfile->ops;

	ops = p_vfile->ops;

	if(NULL != ops->openbyfile)
	{
		err = ops->openbyfile(p_cvfile->pfile, &p_vfile->pfile, ext_name);
	}
	else
	{
		err = E_VFS_OPS;
	}
__vfs_openbyfile:
	if(ENONE != err)
	{
		log_error("openbyfile : 0x%x\n", err);
		vfs_file_close(ppvfile);
	}
    return err;
}

int32_t vfs_openbyclust(void *pvfs, void **ppvfile, uint32_t clust)
{
	if((void *)NULL == *ppvfile)
	{
		*ppvfile = vfs_hdl_malloc();
		if((void *)NULL == *ppvfile)
		{
			return -E_NO_VFS;
		}
	}

	int32_t err;
	vfs_operations_t *ops;
	imount_t *p_vfs = pvfs;
	imount_t *p_vfile = *ppvfile;
	if((void *)NULL == p_vfs)
	{
		err = -E_VFS_HDL;
		goto __vfs_openbyclust;
	}
	p_vfile->ops = p_vfs->ops;
	ops = p_vfs->ops;

	if(NULL != ops->openbyclust)
	{
		err = ops->openbyclust(p_vfs->pfs, &p_vfile->pfile, clust);
	}
	else
	{
		err = -E_VFS_OPS;
	}
__vfs_openbyclust:
	if(ENONE != err)
	{
		vfs_file_close(ppvfile);
	}
	return err;
}

int32_t vfs_createfile(void *pvfs, void **ppvfile, uint32_t *pindex)
{
	if((void *)NULL == *ppvfile)
	{
		*ppvfile = vfs_hdl_malloc();
		if((void *)NULL == *ppvfile)
		{
			return -E_NO_VFS;
		}
	}

	int32_t err;
	vfs_operations_t *ops;
	imount_t *p_vfs = pvfs;
	imount_t *p_vfile = *ppvfile;
	if((void *)NULL == p_vfs)
	{
		err = -E_VFS_HDL;
		goto __vfs_createfile;
	}
	p_vfile->ops = p_vfs->ops;
	ops = p_vfs->ops;

	if(NULL != ops->createfile)
	{
		err = ops->createfile(p_vfs->pfs, &p_vfile->pfile, pindex);
	}
	else
	{
		err = E_VFS_OPS;
	}
__vfs_createfile:
	if(ENONE != err)
	{
		vfs_file_close(ppvfile);
	}
	return err;
}

int32_t vfs_read(void *pvfile, void *buf, uint32_t len)
{
	imount_t *p_vfile = pvfile;
	vfs_operations_t *ops;
	if((void *)NULL == p_vfile)
	{
		return 0;
	}
	ops = p_vfile->ops;
	if(((void *)NULL != ops)  && ((void *)NULL !=  ops->read))
	{
		int32_t res;
		res = ops->read(p_vfile->pfile, buf, len);
		return res;
	}
	return  0;
}

int32_t vfs_write(void *pvfile, void *buf, uint32_t len)
{
	imount_t *p_vfile = pvfile;
	vfs_operations_t *ops;
	if((void *)NULL == p_vfile)
	{
		return 0;
	}
	ops = p_vfile->ops;
	if(((void *)NULL != ops)  && ((void *)NULL !=  ops->write))
	{
		int32_t res;
		res = ops->write(p_vfile->pfile, buf, len);
		return res;
	}
	return 0;
}

int32_t vfs_seek(void *pvfile, int32_t offset, int32_t mode)
{
	imount_t *p_vfile = pvfile;
	vfs_operations_t *ops;
	if((void *)NULL == p_vfile)
	{
		return -E_VFILE_HDL;
	}
	ops = p_vfile->ops;
	if(((void *)NULL != ops)  && ((void *)NULL !=  ops->seek))
	{
		int32_t res;
		res = ops->seek(p_vfile->pfile, offset, mode);
		return res;
	}
	return -E_VFS_OPS;
}
int32_t vfs_file_close(void **ppvfile)
{
	if((void *)NULL == *ppvfile)
	{
		return -E_VFILE_HDL;
	}
	imount_t *p_vfile = *ppvfile;
	vfs_operations_t *ops;
	ops = p_vfile->ops;
	if(((void *)NULL != ops)  && ((void *)NULL !=  ops->close_file))
	{
		int32_t res = E_VFS_OPS;
		if(NULL != (p_vfile->pfile))
		{
			res = ops->close_file(&p_vfile->pfile);
			if(0 != res)
			{
				return -E_FS_PFILE;
			}
		}
		*ppvfile = vfs_fhdl_free(*ppvfile);
		return res;
	}
	return -E_VFS_OPS;
}

int32_t vfs_fs_close(void **ppvfs)
{
	if((void *)NULL == *ppvfs)
	{
		return -E_VFS_HDL;
	}
	imount_t *p_vfs = *ppvfs;
	vfs_operations_t *ops;
	int32_t res  = -E_VFS_OPS;
	ops = p_vfs->ops;
	if(((void *)NULL != ops)  && ((void *)NULL !=  ops->close_fs))
	{
		if(NULL != p_vfs->pfs)
		{
			res = ops->close_fs(&p_vfs->pfs);
		}
	/* if (0 != res) { */
	/* return E_FS_PFILE; */
	/* } */
	/* return res; */
	}

	*ppvfs = vfs_fhdl_free(*ppvfs);
	return res;
}

int32_t vfs_file_name(void *pvfile, void *name, uint32_t len)
{
	imount_t *p_vfile = pvfile;
	vfs_operations_t *ops;
	if((void *)NULL == p_vfile)
	{
		return 0;
	}
	ops = p_vfile->ops;
	if(((void *)NULL != ops)  && ((void *)NULL !=  ops->name))
	{
		return ops->name(p_vfile->pfile, name, len);
	}
	return 0;
}

int32_t vfs_get_attrs(void *pvfile, void *pvfs_attr)
{
	imount_t *p_vfile = pvfile;
	vfs_operations_t *ops;
	if((void *)NULL == p_vfile)
	{
		return 0;
	}
	ops = p_vfile->ops;
	if(((void *)NULL != ops)  && ((void *)NULL !=  ops->fget_attr))
	{
		return ops->fget_attr(p_vfile->pfile, pvfs_attr);
	}
	return 0;
}

int32_t vfs_ioctl(void *pvfile, int cmd, int arg)
{
	imount_t *p_vfile = pvfile;
	vfs_operations_t *ops;
	if((void *)NULL == p_vfile)
	{
		return -E_VFILE_HDL;
	}
	ops = p_vfile->ops;
	/* log_info("ops->ioctl : 0x%x  0x%lx!!\n",ops->ioctl, (uint32_t)&ops->ioctl); */
	if(((void *)NULL != ops)  && ((void *)NULL !=  ops->ioctl))
	{
		return ops->ioctl(p_vfile->pfile, cmd, arg);
	}
	return -E_VFS_OPS;
}

int32_t vfs_file_crc(void *pvfile)
{
	imount_t *p_vfile = pvfile;
	vfs_operations_t *ops;
	if((void *)NULL == p_vfile)
	{
		return 0;
	}
	ops = p_vfile->ops;
	/* log_info("ops->ioctl : 0x%x  0x%lx!!\n",ops->ioctl, (uint32_t)&ops->ioctl); */
	if(((void *)NULL != ops)  && ((void *)NULL !=  ops->file_crc))
	{
		return ops->file_crc(p_vfile->pfile);
	}
	return  0;
}

int32_t kss_media_type_extract(char * filename)
{
	/* !Prerequisite: The input string "filename" must be 4-byte aligned, with the size of 16 bytes. */
	register int32_t wval;
	register int32_t * p = (int32_t *)((uint32_t)filename);
	register int32_t i;
	register int32_t null_pos = 4;
	for(i=1; i<4; i++) {
		__asm__ volatile ("orc.b %0, %1" : "=r"(wval) : "r"(p[i]));
		if(wval != -1) {
			break;
		}
		null_pos += 4;
	}
	if(null_pos != 16) {
		wval = ~wval;
		__asm__ volatile ("ctz %0, %1" : "=r"(i) : "r"(wval));
		null_pos += (i>>3);
	}
	wval = filename[null_pos-1] + filename[null_pos-2] + filename[null_pos-3];
	switch(wval) {
		case 'm'+'p'+'3':	/* 272 */
			wval = 1;
			break;
		case 's'+'1'+'a':	/* 261 */
			wval = 2;
			break;
		case 's'+'m'+'d':	/* 324 */
			wval = 3;
			break;
		case 's'+'s'+'f':	/* 332 */
			wval = 4;
			break;
		case 'i'+'m'+'a':	/* 311 */
			wval = 14;
			break;
		case 'c'+'b'+'k':	/* 304 */
			wval = 32;
			break;
		case 'v'+'b'+'s':	/* 331 */
			wval = 33;
			break;
		default:
			wval = 0;
			break;
	}
	return wval;
}
