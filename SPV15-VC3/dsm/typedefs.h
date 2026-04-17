/**
* @file  		typedef.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-14 16:21
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef __TYPEDEF_H__
#define __TYPEDEF_H__

#include "platform.h"

#ifndef BIT
#define     BIT(n)              (1UL << (n))
#endif

#if 0
typedef unsigned char   u8, bool, BOOL, bit1, BaseType_t;
typedef char            s8;
typedef unsigned short  u16;
typedef signed short    s16;
typedef unsigned int    u32, tu8, tu16, tbool, tu32;
typedef signed int      s32;
typedef unsigned long long u64;

#define FALSE    0
#define TRUE    1
#define false    0
#define true    1

#endif

#ifndef NULL
#define NULL ((void*)0)
#endif

#define B_DEC_RUN_EN     BIT(0)
#define B_DEC_OBUF_EN    BIT(1)
#define B_DEC_ENABLE     (B_DEC_OBUF_EN | B_DEC_RUN_EN)
#define B_DEC_EFFECT     BIT(2) //#define B_DEC_PAUSE       BIT(8)
#define B_DEC_ERR        BIT(3)
#define B_DEC_MIO        BIT(4) //#define B_DEC_PAUSE       BIT(8)

#define B_DEC_PAUSE      BIT(7)
#define B_DEC_KICK       BIT(8)

#define B_REC_RUN        BIT(9)
#define B_DEC_FIRST      BIT(10)



#endif /* DSM_TYPEDEF_H_ */
