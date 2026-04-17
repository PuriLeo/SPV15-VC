#ifndef __DEV_GLOBAL_H__
#define __DEV_GLOBAL_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************GLOBAL0***********************************/
#define DEV_GLOBAL_GLOBAL0_VALUE_MASK                           (0xffffffffUL<<0)
/****GLOBAL0 end****/


/***********************************GLOBAL1***********************************/
#define DEV_GLOBAL_GLOBAL1_VALUE_MASK                           (0xffffffffUL<<0)
/****GLOBAL1 end****/


/***********************************GLOBAL2***********************************/
#define DEV_GLOBAL_GLOBAL2_VALUE_MASK                           (0xffffffffUL<<0)
/****GLOBAL2 end****/


/***********************************GLOBAL3***********************************/
#define DEV_GLOBAL_GLOBAL3_VALUE_MASK                           (0xffffffffUL<<0)
/****GLOBAL3 end****/


/***********************************GLOBAL4***********************************/
#define DEV_GLOBAL_GLOBAL4_VALUE_MASK                           (0xffffffffUL<<0)
/****GLOBAL4 end****/


/***********************************GLOBAL5***********************************/
#define DEV_GLOBAL_GLOBAL5_VALUE_MASK                           (0xffffffffUL<<0)
/****GLOBAL5 end****/


/***********************************GLOBAL6***********************************/
#define DEV_GLOBAL_GLOBAL6_VALUE_MASK                           (0xffffffffUL<<0)
/****GLOBAL6 end****/


/***********************************GLOBAL7***********************************/
#define DEV_GLOBAL_GLOBAL7_VALUE_MASK                           (0xffffffffUL<<0)
/****GLOBAL7 end****/


/***********************************PRIVATE***********************************/
#define DEV_GLOBAL_PRIVATE_VALUE_MASK                           (0xffUL<<0)
/****PRIVATE end****/


/***********************************DEV_GLOBAL register***********************************/
typedef struct{
    __IO    uint32_t    GLOBAL0;                                 /* 0x0    Global Register */
    __IO    uint32_t    GLOBAL1;                                 /* 0x4    Global Register */
    __IO    uint32_t    GLOBAL2;                                 /* 0x8    Global Register */
    __IO    uint32_t    GLOBAL3;                                 /* 0xc    Global Register */
    __IO    uint32_t    GLOBAL4;                                 /* 0x10    Global Register */
    __IO    uint32_t    GLOBAL5;                                 /* 0x14    Global Register */
    __IO    uint32_t    GLOBAL6;                                 /* 0x18    Global Register */
    __IO    uint32_t    GLOBAL7;                                 /* 0x1c    Global Register */
            uint32_t    RESERVED0[56];
    __IO    uint32_t    PRIVATE;                                 /* 0x100    Global Register */
}DEV_GLOBAL_RegDef;
/****DEV_GLOBAL end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
