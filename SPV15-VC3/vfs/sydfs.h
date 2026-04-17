#ifndef __SYDFILE_H__
#define __SYDFILE_H__

#include "kss.h"
#include "typedef.h"

#define	SYDFILE_NAME_LEN		(20)

typedef struct _sydfs
{
    uint32_t base_addr;
    uint32_t group_total;
    uint32_t file_total;
    void    *p_device;
}sydfs_t,SYDFS;

typedef struct _sydfile
{
    uint32_t addr;
    uint32_t length;
    uint32_t fptr;
    uint32_t index;
    SYDFS *pfs;
    uint8_t group[SYDFILE_NAME_LEN];
    uint8_t name[SYDFILE_NAME_LEN];
    uint8_t type;
} SYDFILE, *PSYDFILE, sydfile_t, *psydfile_t;

#endif
