#ifndef __CPU_TYPEDEF_H__
#define __CPU_TYPEDEF_H__

#include <stddef.h>
#include <stdint.h>

#define __I                     volatile const	/* 'read only' permissions    */
#define __O                     volatile        /* 'write only' permissions   */
#define __IO                    volatile        /* 'read / write' permissions */
#define	_IO_(addr)				(addr)

#define BIT(x)					(1UL<<(x))
#define BIT_NONE				(0x0)

#define	ARRAY_LEN(arr)			(sizeof(arr)/sizeof(arr[0]))
#define ARRAY_SIZE(array)		(sizeof(array)/sizeof(array[0]))

typedef unsigned char			u8, bool, BOOL, bit1, BaseType_t;
typedef signed char				s8;
typedef short unsigned int 		u16;
typedef short int				s16;
typedef long unsigned int		u32;
typedef long int				s32;
typedef long long unsigned int	u64;
typedef long long int			s64;

typedef long int				s8x4;

#define FALSE					0
#define TRUE					1
#define false					0
#define true					1

typedef enum
{
	Disable = 0UL,
	Enable  = 1UL
} soc_enable_t;

typedef enum
{
	Reset = 0UL,
	Set = 1UL
} soc_set_t;

typedef enum
{
	False = 0UL,
	True = 1UL
} soc_bool_t;

#endif

   
