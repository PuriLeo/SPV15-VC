#ifndef __DEV_INT_H__
#define __DEV_INT_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************INT_CLKEN1***********************************/
#define DEV_INT_CLKEN1_MEM                                      (0x1UL<<14)
#define DEV_INT_CLKEN1_HST                                      (0x1UL<<13)
#define DEV_INT_CLKEN1_DEV                                      (0x1UL<<12)
#define DEV_INT_CLKEN1_RAM0                                     (0x1UL<<5)
#define DEV_INT_CLKEN1_ROM0                                     (0x1UL<<4)
#define DEV_INT_CLKEN1_CACHE                                    (0x1UL<<3)
#define DEV_INT_CLKEN1_NORC                                     (0x1UL<<2)
#define DEV_INT_CLKEN1_SYS                                      (0x1UL<<1)
#define DEV_INT_CLKEN1_CPU                                      (0x1UL<<0)
/****INT_CLKEN1 end****/


/***********************************DEV_INT register***********************************/
typedef struct{
            uint32_t    RESERVED0;
    __IO    uint32_t    CLKEN1;                                  /* 0x4    Sleep Mode Clock Control */
}DEV_INT_RegDef;
/****DEV_INT end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
