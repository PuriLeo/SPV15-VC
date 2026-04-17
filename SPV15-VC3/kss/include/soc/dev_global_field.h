#ifndef __DEV_GLOBAL_FIELD_H__
#define __DEV_GLOBAL_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************0***********************************/
typedef struct{
    __IO uint32_t VALUE               : 32;
}DEV_GLOBAL_0_Field;
/****DEV_GLOBAL0 end****/

/***********************************1***********************************/
typedef struct{
    __IO uint32_t VALUE               : 32;
}DEV_GLOBAL_1_Field;
/****DEV_GLOBAL1 end****/

/***********************************2***********************************/
typedef struct{
    __IO uint32_t VALUE               : 32;
}DEV_GLOBAL_2_Field;
/****DEV_GLOBAL2 end****/

/***********************************3***********************************/
typedef struct{
    __IO uint32_t VALUE               : 32;
}DEV_GLOBAL_3_Field;
/****DEV_GLOBAL3 end****/

/***********************************4***********************************/
typedef struct{
    __IO uint32_t VALUE               : 32;
}DEV_GLOBAL_4_Field;
/****DEV_GLOBAL4 end****/

/***********************************5***********************************/
typedef struct{
    __IO uint32_t VALUE               : 32;
}DEV_GLOBAL_5_Field;
/****DEV_GLOBAL5 end****/

/***********************************6***********************************/
typedef struct{
    __IO uint32_t VALUE               : 32;
}DEV_GLOBAL_6_Field;
/****DEV_GLOBAL6 end****/

/***********************************7***********************************/
typedef struct{
    __IO uint32_t VALUE               : 32;
}DEV_GLOBAL_7_Field;
/****DEV_GLOBAL7 end****/

/***********************************PRIVATE***********************************/
typedef struct{
    __IO uint32_t VALUE               : 8;
         uint32_t RESERVED0           : 24;
}DEV_GLOBAL_PRIVATE_Field;
/****DEV_GLOBALPRIVATE end****/

/***********************************DEV_GLOBAL register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    GLOBAL0;                                 /* 0x0    Global Register */
        DEV_GLOBAL_0_Field    GLOBAL0_f;
    };
    union
    {
        __IO    uint32_t    GLOBAL1;                                 /* 0x4    Global Register */
        DEV_GLOBAL_1_Field    GLOBAL1_f;
    };
    union
    {
        __IO    uint32_t    GLOBAL2;                                 /* 0x8    Global Register */
        DEV_GLOBAL_2_Field    GLOBAL2_f;
    };
    union
    {
        __IO    uint32_t    GLOBAL3;                                 /* 0xc    Global Register */
        DEV_GLOBAL_3_Field    GLOBAL3_f;
    };
    union
    {
        __IO    uint32_t    GLOBAL4;                                 /* 0x10    Global Register */
        DEV_GLOBAL_4_Field    GLOBAL4_f;
    };
    union
    {
        __IO    uint32_t    GLOBAL5;                                 /* 0x14    Global Register */
        DEV_GLOBAL_5_Field    GLOBAL5_f;
    };
    union
    {
        __IO    uint32_t    GLOBAL6;                                 /* 0x18    Global Register */
        DEV_GLOBAL_6_Field    GLOBAL6_f;
    };
    union
    {
        __IO    uint32_t    GLOBAL7;                                 /* 0x1c    Global Register */
        DEV_GLOBAL_7_Field    GLOBAL7_f;
    };
    uint32_t    RESERVED0[56];
    union
    {
        __IO    uint32_t    PRIVATE;                                 /* 0x100    Global Register */
        DEV_GLOBAL_PRIVATE_Field    PRIVATE_f;
    };
}DEV_GLOBAL_RegDef_f;
/****DEV_GLOBAL end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
