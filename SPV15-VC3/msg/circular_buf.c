#include "kss.h"
#include "circular_buf.h"

void cbuf_init(cbuffer_t *cbuffer, void *buf, u32 size)
{
	cpu_enter_critical();
	cbuffer->begin = (u8 *)buf;
	cbuffer->end = cbuffer->begin + size;
	cbuffer->read_ptr = cbuffer->begin;
	cbuffer->write_ptr = cbuffer->begin;
	cbuffer->data_len = 0;
	cbuffer->total_len = size;
	cpu_exit_critical();
}

u32 cbuf_read(cbuffer_t *cbuffer, void *buf, u32 len)
{
	if(!len)
	{
		return 0;
	}
	cpu_enter_critical();
	if(len > cbuffer->data_len)
	{
		len = cbuffer->data_len;
	}
	u32 buf_tail_len = cbuffer->end - cbuffer->read_ptr;
	if(buf_tail_len >= len)
	{
		brom_memcpy(buf,cbuffer->read_ptr,len);
		cbuffer->read_ptr += len;
		if(cbuffer->read_ptr >= cbuffer->end)
		{
			cbuffer->read_ptr = cbuffer->begin;
		}
	}
	else
	{
		brom_memcpy(buf,cbuffer->read_ptr,buf_tail_len);
		brom_memcpy(buf + buf_tail_len,cbuffer->begin,len - buf_tail_len);
		cbuffer->read_ptr = cbuffer->begin + (len - buf_tail_len);
	}
	cbuffer->data_len -= len;
	cpu_exit_critical();
	return len;
}

u32 cbuf_write(cbuffer_t *cbuffer, void *buf, u32 len)
{
	if(!len)
	{
		return 0;
	}
	cpu_enter_critical();
	if(len > cbuf_get_available_space(cbuffer))
	{
		len = cbuf_get_available_space(cbuffer);
	}
	u32 buf_tail_len = cbuffer->end - cbuffer->write_ptr;
	if(buf_tail_len >= len)
	{
		brom_memcpy(cbuffer->write_ptr,buf,len);
		cbuffer->write_ptr += len;
		if(cbuffer->write_ptr >= cbuffer->end)
		{
			cbuffer->write_ptr = cbuffer->begin;
		}
	}
	else
	{
		brom_memcpy(cbuffer->write_ptr,buf,buf_tail_len);
		brom_memcpy(cbuffer->begin,buf + buf_tail_len,len - buf_tail_len);
		cbuffer->write_ptr = cbuffer->begin + (len - buf_tail_len);
	}
	cbuffer->data_len += len;
	cpu_exit_critical();
	return len;
}

uint32_t cbuf_read_block(cbuffer_t *cbuffer, void *buf, uint32_t len)
{
	if(!len)
	{
		return 0;
	}
	cpu_enter_critical();
	if(len > cbuffer->data_len)
	{
		len = cbuffer->data_len;
	}
	uint32_t buf_tail_len = cbuffer->end - cbuffer->read_ptr;
	if(buf_tail_len >= len)
	{
		brom_memcpy(buf,cbuffer->read_ptr,len);
		cbuffer->read_ptr += len;
		if(cbuffer->read_ptr >= cbuffer->end)
		{
			cbuffer->read_ptr = cbuffer->begin;
		}
	}
	else
	{
		brom_memcpy(buf,cbuffer->read_ptr,buf_tail_len);
		brom_memcpy(buf + buf_tail_len,cbuffer->begin,len - buf_tail_len);
		cbuffer->read_ptr = cbuffer->begin + (len - buf_tail_len);
	}
	cbuffer->data_len -= len;
	cpu_exit_critical();
	return len;
}

uint32_t cbuf_write_block(cbuffer_t *cbuffer, void *buf, uint32_t len)
{
	if(!len)
	{
		return 0;
	}
	cpu_enter_critical();
	if(len > cbuf_get_available_space(cbuffer))
	{
		len = cbuf_get_available_space(cbuffer);
	}
	uint32_t buf_tail_len = cbuffer->end - cbuffer->write_ptr;
	if(buf_tail_len >= len)
	{
		brom_memcpy(cbuffer->write_ptr,buf,len);
		cbuffer->write_ptr += len;
		if(cbuffer->write_ptr >= cbuffer->end)
		{
			cbuffer->write_ptr = cbuffer->begin;
		}
	}
	else
	{
		brom_memcpy(cbuffer->write_ptr,buf,buf_tail_len);
		brom_memcpy(cbuffer->begin,buf + buf_tail_len,len - buf_tail_len);
		cbuffer->write_ptr = cbuffer->begin + (len - buf_tail_len);
	}
	cbuffer->data_len += len;
	cpu_exit_critical();
	return len;
}

u32 cbuf_lifo_write(cbuffer_t *cbuffer, void *buf, u32 len)
{
	return 0;
}

u32 cbuf_is_write_able(cbuffer_t *cbuffer, u32 len)
{
	return (cbuf_get_available_space(cbuffer) >= len);
}

void *cbuf_write_alloc(cbuffer_t *cbuffer, u32 *len)
{
	return NULL;
}

void  cbuf_write_updata(cbuffer_t *cbuffer, u32 len)
{

}

void *cbuf_read_alloc(cbuffer_t *cbuffer, u32 *len)
{
	return NULL;
}

void cbuf_read_updata(cbuffer_t *cbuffer, u32 len)
{

}

void cbuf_clear(cbuffer_t *cbuffer)
{
	cpu_enter_critical();
	cbuffer->read_ptr = cbuffer->begin;
	cbuffer->write_ptr = cbuffer->begin;
	cbuffer->data_len = 0;
	cpu_exit_critical();
}

u32 cbuf_rewrite(cbuffer_t *cbuffer, void *begin, void *buf, u32 len)
{
	return 0;
}

void  cbuf_discard_prewrite(cbuffer_t *cbuffer)
{

}

void cbuf_updata_prewrite(cbuffer_t *cbuffer)
{

}

u32 cbuf_prewrite(cbuffer_t *cbuffer, void *buf, u32 len)
{
	return 0;
}
