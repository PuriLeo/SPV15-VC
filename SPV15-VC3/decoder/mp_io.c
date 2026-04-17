/**
* @file  		mp_io.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-14 18:00
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#include "vfs.h"
#include "decoder_mge.h"

#define LOG_TAG_CONST       MP_IO
#define LOG_TAG             "[mp_io]"
#include "log.h"
#include "app_config.h"

int sound_output(void *obj, void *data, int len)
{
	sound_out_obj *out_obj = (sound_out_obj *)obj;
//	log_info("sound_output %x:%d\r\n",out_obj->p_obuf,out_obj->p_obuf_cnt);
	void* addr =(void*)(((uint32_t)out_obj->p_obuf)+out_obj->p_obuf_cnt);
	brom_memcpy(
			addr,
			data,
			len);
	out_obj->p_obuf_cnt += len;
	log_info("sound_output %x:%d\r\n",addr,out_obj->p_obuf_cnt);


	return 0;
}


int mp_input(void *priv, u32 addr, void *buf, int len)
{

    dec_obj *obj = priv;
    void* fp = obj->p_file;
    log_debug("mp_input:%d,%x,%d\r\n",addr,buf,len);
    vfs_seek(fp, addr, SEEK_SET);
    int rlen = vfs_read(fp, buf, len);
//    log_debug("rlen:%d\r\n",rlen);
    return rlen;
}
//出数接口，data是出数的起始地址，len是长度（byte），priv为传入的
int mp_output(void *priv, void *data, int len)
{

    dec_obj *obj = priv;
//    log_info("mp_output:%x,%x\r\n",obj,&obj->sound);
    return sound_output(&obj->sound, data, len);
}


