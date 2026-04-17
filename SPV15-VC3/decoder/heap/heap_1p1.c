/**
* @file  		heap_1p1.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-09-09 16:27
* @version     	V0.2
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*
*	malloc可以不释放，但调用free时，必须按照malloc的顺序，反向free。否则出错
*
* +v0.1
* 	修改heap增长方向，低地址向高地址增长 修改为 高地址向地址
*
* +0.2
* 	增加heap增长方向选择，当使用midi时，增长方向由高到低，不适用时，方向为由低到高
*/


#include "platform.h"
#include "heap.h"
#include "app_modules.h"

#define LOG_TAG_CONST       HEAP_1P1
#define LOG_TAG             "[heap_1p1]"
#include "log.h"
#include "app_config.h"



/*
 * malloc 与 free的使用：
 * malloc可以不释放，但调用free时，必须按照malloc的顺序，反向free。否则出错
 * */
typedef struct
{
	void* addr;
	int32_t len;
}kss_heap_info_t;

static void* kss_heap_addr;
static volatile int32_t kss_heap_len;
static volatile int32_t kss_heap_cnt;
#if KSS_HEAP_TRACE_MAX==1
static int32_t kss_heap_cnt_max;
#endif

#if DECODER_MIDI_EN==1 || DECODER_MIDI_CTRL_EN==1

void kss_heap_init(void* heap_pool,int32_t heap_len)
{
	log_debug("heap_pool:%x\n",heap_pool);

	heap_len = heap_len & (~(sizeof(void*) - 1UL));
	log_debug("heap_len:%x\n",heap_len);
	kss_heap_addr = heap_pool+heap_len;
	kss_heap_len = heap_len;
	kss_heap_cnt = 0;
#if KSS_HEAP_TRACE_MAX==1
	kss_heap_cnt_max = 0;
#endif
}

/*
 * 重新标定heap 的大小，相对调动
 * */
void kss_heap_revise_size(int32_t delta_size)
{

	kss_heap_len+=delta_size;
	//log_info("kss_heap_cnt_max 0x%x -> 0x%x\r\n", kss_heap_cnt_max,kss_heap_len);
#if KSS_HEAP_TRACE_MAX==1
	kss_heap_cnt_max=0;
#endif
}

void* kss_malloc(int size)
{
	int align_v;
	int len;//需要开辟的空间
	void* addr=0;//需要返回的地址

	//len的每次加都是对齐到sizeof(void*)
	len = sizeof(kss_heap_info_t);
	align_v = (sizeof(void*) - (len & (sizeof(void*) - 1)))& (sizeof(void*) - 1);
	len += align_v;
	len += size;
	align_v = (sizeof(void*) - (len & (sizeof(void*) - 1))) & (sizeof(void*) - 1);
	len += align_v;

	if (kss_heap_cnt+ len > kss_heap_len)
	{
		log_error("heap insufficient space:%d,%d,%d\r\n",kss_heap_cnt,len,kss_heap_len);
		//while(1);
	}
	else
	{



		kss_heap_cnt += len;
		kss_heap_info_t * info = (void*)((uint8_t*)kss_heap_addr - kss_heap_cnt);
		addr = (void*)((uint8_t*)kss_heap_addr - kss_heap_cnt + sizeof(kss_heap_info_t) );
		info->addr = addr;
		info->len = len;


		log_debug("heap create 0x%x,%d\r\n", (uint32_t)addr,len);
#if KSS_HEAP_TRACE_MAX==1
		if (kss_heap_cnt_max < kss_heap_cnt)
		{
			kss_heap_cnt_max = kss_heap_cnt;
			log_info("kss_heap_cnt_max 0x%x -> 0x%x\r\n", kss_heap_cnt_max,kss_heap_len);
		}
#endif
	}

	return addr;
}

void* kss_calloc(int count,int size)
{

	void* addr = kss_malloc(count*size);
	brom_memset(addr,0,count*size);
	return addr;
}

void kss_free(void* block)
{
	int align_v;
	int len;
	kss_heap_info_t* info;

	len = sizeof(kss_heap_info_t);
	align_v = (sizeof(void*) - (len & (sizeof(void*) - 1))) & (sizeof(void*) - 1);
	len += align_v;

	info = (kss_heap_info_t* )((uint8_t*)block - len);
	if(info->addr!=block)
	{
		log_error("free not heap addr\r\n");
	}
	else
	{

		int32_t delta= (((uint8_t*)kss_heap_addr - (uint8_t*)info)) ;
		if(delta == kss_heap_cnt)//释放的空间是刚申请的空间
		{
			log_debug("free just created heap addr\r\n");
			kss_heap_cnt -= info->len;
		}
		else
		{
			log_error("free not just created heap addr:%x\r\n",block);
		}
	}

}

void kss_free_all()
{
	kss_heap_cnt=0;
#if KSS_HEAP_TRACE_MAX==1
	kss_heap_cnt_max=0;
#endif
}

int kss_get_heap_remain()
{
	return kss_heap_len-kss_heap_cnt;
}

int32_t kss_get_heap_cnt()
{
	return kss_heap_cnt;
}
/*
 * 直接释放到某处
 * */
void kss_free_to(int32_t cnt)
{
	kss_heap_cnt=cnt;
}
#else

void kss_heap_init(void* heap_pool,int32_t heap_len)
{
	log_debug("heap_pool:%x\n",heap_pool);

	heap_len = heap_len & (~(sizeof(void*) - 1UL));
	log_debug("heap_len:%x\n",heap_len);
//	kss_heap_addr = heap_pool+heap_len;

	kss_heap_addr = heap_pool;
	kss_heap_len = heap_len;
	kss_heap_cnt = 0;
#if KSS_HEAP_TRACE_MAX==1
	kss_heap_cnt_max = 0;
#endif
}

/*
 * 重新标定heap 的大小，相对调动
 * */
void kss_heap_revise_size(int32_t delta_size)
{

	kss_heap_len+=delta_size;
	//log_info("kss_heap_cnt_max 0x%x -> 0x%x\r\n", kss_heap_cnt_max,kss_heap_len);
#if KSS_HEAP_TRACE_MAX==1
	kss_heap_cnt_max=0;
#endif
}

void* kss_malloc(int size)
{
	int align_v;
	int len;//需要开辟的空间
	void* addr=0;//需要返回的地址

	//len的每次加都是对齐到sizeof(void*)
	len = sizeof(kss_heap_info_t);
	align_v = (sizeof(void*) - (len & (sizeof(void*) - 1)))& (sizeof(void*) - 1);
	len += align_v;
	len += size;
	align_v = (sizeof(void*) - (len & (sizeof(void*) - 1))) & (sizeof(void*) - 1);
	len += align_v;

	if (kss_heap_cnt+ len > kss_heap_len)
	{
		log_error("heap insufficient space:%d,%d,%d\r\n",kss_heap_cnt,len,kss_heap_len);
		//while(1);
	}
	else
	{


		kss_heap_info_t * info = (void*)((uint8_t*)kss_heap_addr + kss_heap_cnt  );
		addr = (void*)((uint8_t*)kss_heap_addr + kss_heap_cnt + sizeof(kss_heap_info_t));
		info->addr = addr;
		info->len = len;

		kss_heap_cnt += len;

		log_debug("heap create 0x%x,%d\r\n", (uint32_t)addr,len);
#if KSS_HEAP_TRACE_MAX==1
		if (kss_heap_cnt_max < kss_heap_cnt)
		{
			kss_heap_cnt_max = kss_heap_cnt;
			log_info("kss_heap_cnt_max 0x%x -> 0x%x\r\n", kss_heap_cnt_max,kss_heap_len);
		}
#endif
	}

	return addr;
}

void* kss_calloc(int count,int size)
{

	void* addr = kss_malloc(count*size);
	brom_memset(addr,0,count*size);
	return addr;
}

void kss_free(void* block)
{
	int align_v;
	int len;
	kss_heap_info_t* info;

	len = sizeof(kss_heap_info_t);
	align_v = (sizeof(void*) - (len & (sizeof(void*) - 1))) & (sizeof(void*) - 1);
	len += align_v;

	info = (kss_heap_info_t* )((uint8_t*)block - len);
	if(info->addr!=block)
	{
		log_error("free not heap addr\r\n");
	}
	else
	{

		block = 0;
		int32_t delta= ((uint8_t*)info) - ((uint8_t*)kss_heap_addr) + info->len;
		if(delta == kss_heap_cnt)//释放的空间是刚申请的空间
		{
			log_info("free just created heap addr\r\n");
			kss_heap_cnt -= info->len;
		}
		else
		{
			log_info("free not just created heap addr\r\n");
		}
	}

}

void kss_free_all()
{
	kss_heap_cnt=0;
#if KSS_HEAP_TRACE_MAX==1
	kss_heap_cnt_max=0;
#endif
}

int kss_get_heap_remain()
{
	return kss_heap_len-kss_heap_cnt;
}

int32_t kss_get_heap_cnt()
{
	return kss_heap_cnt;
}
/*
 * 直接释放到某处
 * */
void kss_free_to(int32_t cnt)
{
	kss_heap_cnt=cnt;
}
#endif

