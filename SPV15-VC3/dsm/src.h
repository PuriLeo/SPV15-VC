/**
* @file  		src.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-20 09:35
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_SRC_H_
#define DSM_SRC_H_

#include "typedefs.h"



typedef struct _SRC_INFO
{
	uint32_t type;
	uint32_t work_buf[25];
}src_info;


typedef struct _src_io_context
{
	void* priv;
	int (*output)(void *priv,void *data,int len);
}src_io_context;

typedef struct _src_struct_api
{
	u32 (*need_buf)();
	s32* (*open)(u32 *ptr,s32 in_sr,s32 out_sr,src_io_context *rsio);
	s32 (*run)(u32 *ptr,s16 *inbuf,s32 len);
	u32 (*config)(u32 *work_buf,u32 cmd,void* parm);
}src_struct_api;


typedef struct _src_para_struct
{

}src_para_struct;

typedef struct _src_buf
{
	src_io_context 	*io;
	src_para_struct para;
	src_struct_api 	*ops;
	src_info 		info;
//	s16 			buff[SRC_MAX_BUFF];//用于计算的暂存buf，

}src_buff;

enum SRC_CMD {
    SRC_CMD_NONE = 0,
    SRC_CMD_INSR_SET,
    SRC_CMD_INSR_INC_SET,
    SRC_CMD_GET_WORKBUFF_LEN_AND_TYPE,
    SRC_CMD_BUILD_TIME_GET,

};

#endif /* DSM_SRC_H_ */
