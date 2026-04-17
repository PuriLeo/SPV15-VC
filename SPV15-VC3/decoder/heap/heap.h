/**
* @file  		heap.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-09-09 16:55
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef HEAP_HEAP_H_
#define HEAP_HEAP_H_

//#define KSS_HEAP_POOL_LEN (17*1024-256)
#if SOC_INDEX==15
#define KSS_HEAP_POOL_LEN (19*1024-256)
#else
#define KSS_HEAP_POOL_LEN (17*1024-256)
#endif

#define KSS_HEAP_TRACE_MAX 1
void kss_heap_init(void* heap_pool,int32_t heap_len);
void* kss_malloc(int size);
void* kss_calloc(int count,int size);
void kss_free(void* block);
void kss_free_all();
int32_t kss_get_heap_cnt();
int kss_get_heap_remain();
void kss_free_to(int32_t cnt);//！！！危险，别用

void kss_heap_revise_size(int32_t delta_size);

#endif /* HEAP_HEAP_H_ */
