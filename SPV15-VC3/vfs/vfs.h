#ifndef __VFS_H__
#define	__VFS_H__

#include "kss.h"

#define SEEK_SET	0	/* Seek from beginning of file.  */
#define SEEK_CUR	1	/* Seek from current position.  */
#define SEEK_END	2	/* Seek from end of file.  */

#define F_ATTR_RO       0x01
#define F_ATTR_ARC      0x02
#define F_ATTR_DIR      0x04
#define F_ATTR_VOL      0x08


typedef enum
{
	FileAttribute_None=0,
	FileAttribute_MP3=1,
	FileAttribute_S1A=2,
	FileAttribute_MIDI=3,//普通midi文件
	FileAttribute_SF2=4,//普通sound found

	FileAttribute_KeySoundfont=5,//在琴键模式下，soundfont的属性
	FileAttribute_KeyMIDI_Preset=6,//在琴键模式下，soundfont中的preset
	FileAttribute_KeyMIDI_Voice=7,//在琴键模式下，soundfont中的voice
	FileAttribute_AccompanyMIDI=8,//在琴键模式下，伴奏的midi文件
	FileAttribute_TimbreNumber=9,//在琴键模式下，soundfont中资源文件中普通乐器音色的数量
	FileAttribute_PercussionNumber=10,//在琴键模式下，soundfont中打击乐器音色的数量

	FileAttribute_IMA=14,//
	FileAttribute_SILK=15,//
	FileAttribute_WAV=16,//
	FileAttribute_GRP=17,	//文件组
	FileAttribute_CBK=32,//
	FileAttribute_VBS=33,//
	FileAttribute_CLT=34,//
	FileAttribute_GIF=40,//
	FileAttribute_number,
}player_file_attribute_t;

#define MUSIC_POSTFIX_NUM 41
typedef struct _vfs_attr
{
    uint8_t attr;		//属性
    uint8_t type;
    uint32_t fsize;		//文件大小
    uint32_t sclust;	//地址
}vfs_attr_t;

enum
{
	FS_IOCTL_GET_FILE_NUM,
	FS_IOCTL_FILE_CHECK,
	FS_IOCTL_GET_ERR_CODE,   //暂不支持
	FS_IOCTL_FREE_CACHE,
	FS_IOCTL_SET_NAME_FILTER,  //设置文件过滤
	FS_IOCTL_GET_FOLDER_INFO,  //获取文件夹序号和文件夹内文件数目
	FS_IOCTL_SET_LFN_BUF,   // 512
	FS_IOCTL_SET_LDN_BUF,   // 512

	FS_IOCTL_SET_EXT_TYPE,  //设置后缀类型
	FS_IOCTL_OPEN_DIR,    //打开目录
	FS_IOCTL_ENTER_DIR,   //进入目录
	FS_IOCTL_EXIT_DIR,    //退出
	FS_IOCTL_GET_DIR_INFO,  //获取目录信息

	FS_IOCTL_GETFILE_BYNAME_INDIR, //由歌曲名称获得歌词

	FS_IOCTL_GET_DISP_INFO, //用于长文件名获取

	FS_IOCTL_MK_DIR, //创建文件夹
	FS_IOCTL_GET_ENCFOLDER_INFO, //获取录音文件信息i
	FS_IOCTL_SET_VOL, // 设置卷标
	FS_IOCTL_DIR_FILE_TOTAL,
	FS_IOCTL_FILE_TOTAL,
	FS_IOCTL_FS_TOTAL,
	FS_IOCTL_FILE_ATTR,
	FS_IOCTL_FILE_SYNC,
	FS_IOCTL_FILE_INDEX,
	FS_IOCTL_FS_INDEX,
	FS_IOCTL_RESET_VFSCAN,
};

typedef struct _vfs_operations
{
	const char *fs_type;
	void (*init)(void);
	int32_t (*mount)(void **ppfs, void *p_device);
	int32_t (*openbypath)(void *pfs, void **ppfile, const char *path);
	int32_t (*openbyindex)(void *pfs, void **ppfile, uint32_t index);
	int32_t (*openbyfile)(void *pcvfile, void **ppfile, void *ext_name);
	int32_t (*openbyclust)(void *pfs, void **ppfile, uint32_t clust);
	int32_t (*createfile)(void *pfs, void **ppfile, uint32_t *pindex);
	int32_t (*read)(void *pfile, void *buff, uint32_t len);
	int32_t (*write)(void *pfile, void *buff, uint32_t len);
	int32_t (*seek)(void *pfile, int32_t offset, int32_t mode);
	int32_t (*close_fs)(void **ppfs);
	int32_t (*close_file)(void **ppfile);
	int32_t (*fdelete)(void *);
	int32_t (*fget_attr)(void *, void *attr);
	int32_t (*flen)(void *, uint32_t *parm);
	int32_t (*ftell)(void *, uint32_t *parm);
	int32_t (*name)(void *, void *name, uint32_t len);
	int32_t (*ioctl)(void *, int32_t cmd, int32_t arg);
//	int32_t (*fscan_interrupt)(struct vfscan *, void *, const char *path, uint8_t max_deepth, int32_t (*callback)(void));
//	void (*fscan_release)(struct vfscan *);
//	int32_t (*fsel)(struct vfscan *, void *, int32_t sel_mode, void **, int32_t);
	int32_t (*file_crc)(void *pfile);
}vfs_operations_t;

typedef struct _imount
{
	vfs_operations_t *ops;
	union
	{
		void *pfs;
		void *pfile;
	};
}imount_t;

#define REGISTER_VFS_OPERATIONS(ops) \
	const struct vfs_operations ops SEC(.vfs_operations)



imount_t *vfs_hdl_malloc(void);
imount_t *vfs_fhdl_free(imount_t *pvfs);

void vfs_resource_init(void);

void vfs_init(void);
int32_t vfs_mount(void **ppvfs, void *device, void *type);
int32_t vfs_openbypath(void *pvfs, void **ppvfile, const char *path);
int32_t vfs_openbyindex(void *pvfs, void **ppvfile, uint32_t index);
int32_t vfs_openbyfile(void *pcvfile, void **ppvfile, void *ext_name);
int32_t vfs_createfile(void *pvfs, void **ppvfile, uint32_t *pindex);
int32_t vfs_read(void *pvfile, void *buf, uint32_t len);
int32_t vfs_write(void *pvfile, void *buf, uint32_t len);
int32_t vfs_seek(void *pvfile, int32_t offset, int32_t mode);
int32_t vfs_file_close(void **ppvfile);
int32_t vfs_fs_close(void **ppvfs);
int32_t vfs_file_name(void *pvfile, void *name, uint32_t len);
int32_t vfs_get_attrs(void *pvfile, void *pvfs_attr);
int32_t vfs_ioctl(void *pvfile, int cmd, int arg);

#define VFS_FILE_NAME_LEN			20
extern char g_file_sname[VFS_FILE_NAME_LEN];

#endif
