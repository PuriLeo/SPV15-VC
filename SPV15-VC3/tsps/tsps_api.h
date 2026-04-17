/**
* @file  		tsps_api.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-09-13 15:22
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef __TSPS_API_H__
#define __TSPS_API_H__

#include "typedef.h"
#include "heap.h"

#define TSPS_MALLOC kss_malloc
#define TSPS_FREE kss_free

typedef struct _tsps_pata_struct_
{
	uint32_t framelen;
	uint32_t insample;
	uint32_t speed;
	uint32_t pitch;

} tsps_para_struct;

typedef struct _tsps_io_api_
{
    void *priv;
    int(*output)(void *priv, void *data, int len);
} tsps_io_context_t;

typedef struct  _tsps_struct_api_
{
    uint32_t (*need_buf)(int srv);
    int32_t (*open)(unsigned int *ptr, tsps_para_struct *tsps_para, tsps_io_context_t *rs_io);
    int32_t (*run)(unsigned int *ptr, short *inbuf, int len);
    int32_t (*get_outlen)(unsigned int *ptr);
} tsps_struct_ops;

tsps_struct_ops *get_tsps_context();
void* tsps_api(void* work_buf,uint32_t insample,uint32_t framelen,uint32_t speed,uint32_t pitch);

#endif /* TSPS_TSPS_API_H_ */
