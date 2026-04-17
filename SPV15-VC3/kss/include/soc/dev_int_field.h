#ifndef __DEV_INT_FIELD_H__
#define __DEV_INT_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************CLKEN1***********************************/
typedef struct{
    __IO uint32_t CPU                 : 1;
    __IO uint32_t SYS                 : 1;
    __IO uint32_t NORC                : 1;
    __IO uint32_t CACHE               : 1;
    __IO uint32_t ROM0                : 1;
    __IO uint32_t RAM0                : 1;
         uint32_t RESERVED0           : 1;
         uint32_t RESERVED1           : 1;
         uint32_t RESERVED2           : 1;
         uint32_t RESERVED3           : 1;
         uint32_t RESERVED4           : 1;
         uint32_t RESERVED5           : 1;
    __IO uint32_t DEV                 : 1;
    __IO uint32_t HST                 : 1;
    __IO uint32_t MEM                 : 1;
         uint32_t RESERVED6           : 1;
         uint32_t RESERVED7           : 16;
}DEV_INT_CLKEN1_Field;
/****DEV_INTCLKEN1 end****/

/***********************************DEV_INT register***********************************/
typedef struct{
    uint32_t    RESERVED0;
    union
    {
        __IO    uint32_t    CLKEN1;                                  /* 0x4    Sleep Mode Clock Control */
        DEV_INT_CLKEN1_Field    CLKEN1_f;
    };
}DEV_INT_RegDef_f;
/****DEV_INT end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
