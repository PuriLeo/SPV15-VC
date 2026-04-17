/**
* @file  		decoder_point.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-09-27 13:47
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/

#include "decoder_api.h"

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[decoder_point]"
#include "log.h"
#include "app_config.h"

u32 dp_buff_len()
{
    dp_buff *p_dbuf = (void *)0;
    return sizeof(dp_buff) - ((u32)&p_dbuf->buff[0] - (u32)p_dbuf);
}

bool get_dp(dec_obj* obj,dp_buff* dbuff)
{
	decoder_ops_t *ops;
	if((0==obj)|| (0==dbuff))
	{
		log_info(" get decoder point buf null\n");
		return false;
	}

	u32 t_size;
	u32 size = (u32)&dbuff->buff[0] - (u32)dbuff;
	size = sizeof(dp_buff) - size;

	ops = obj->dec_ops;
	bool bres;
	u32 level = global_irq_nested_disable();

	t_size = ops->need_bpbuf_size();
	if(t_size <= size)
	{
		log_info(" get_dp\n");
		brom_memcpy(&dbuff->buff[0], (void *)ops->get_bp_inf(obj->p_dbuf), t_size);
		dbuff->len = t_size;
		dbuff->crc = 0x55aa;
		bres = true;
	}
	else
	{
		log_info(" err dp size %d %d\n", t_size, size);
		bres = false;
	}

	global_irq_nested_enable(level);
	return bres;
}

void *check_dp(dp_buff *dbuff)
{
	u16 crc;
    if (NULL == dbuff) {
        log_info("  check decoder point buf null\n");
        return NULL;
    }
#if 1
    u32 len = dbuff->len;
    if ((0 == len) || (len > dp_buff_len()))
    {
    	return NULL;
    }
    crc =0x55aa;
    if ((0 != crc) && (crc == dbuff->crc))
#else
    if ((crc == dbuff->crc))
#endif
    {
         log_info(" decoder point check succ\n");
        /* log_info_hexdump(&dbuff->buff[0], dbuff->len); */
        return &dbuff->buff[0];
    }
    else
    {
        log_info(" docoder_point err, crc: 0x%x 0x%x\n", crc, dbuff->crc);
        /* log_info_hexdump(&dbuff->buff[0], dbuff->len); */
        return NULL;
    }
}

void clear_dp(dp_buff *dbuff)
{

    if (0 == dbuff) {
        return;
    }
    memset(&dbuff->crc, 0, sizeof(dp_buff) - 4);
}

void clear_dp_buff(void *buff)
{

    if (0 == buff) {
        return;
    }
    memset(buff, 0, sizeof(dp_buff) - 8);
}
