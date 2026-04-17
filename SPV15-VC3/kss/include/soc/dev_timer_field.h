#ifndef __DEV_TIMER_FIELD_H__
#define __DEV_TIMER_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************IE***********************************/
typedef struct{
    __IO uint32_t TIMER0              : 1;
    __IO uint32_t TIMER1              : 1;
         uint32_t RESERVED0           : 5;
    __IO uint32_t CAPTURE0            : 1;
    __IO uint32_t CAPTURE1            : 1;
         uint32_t RESERVED1           : 6;
    __IO uint32_t DMA_EN0             : 1;
    __IO uint32_t DMA_EN1             : 1;
         uint32_t RESERVED2           : 14;
}DEV_TIMER_IE_Field;
/****DEV_TIMERIE end****/

/***********************************PD***********************************/
typedef struct{
    __IO uint32_t TIMER0              : 1;
    __IO uint32_t TIMER1              : 1;
         uint32_t RESERVED0           : 6;
    __IO uint32_t CAPTURE0            : 1;
    __IO uint32_t CAPTURE1            : 1;
         uint32_t RESERVED1           : 22;
}DEV_TIMER_PD_Field;
/****DEV_TIMERPD end****/

/***********************************n_CTL***********************************/
typedef struct{
    __IO uint32_t RUN                 : 1;
    __IO uint32_t RELOAD_EN           : 1;
    __IO uint32_t DIRECTION           : 1;
    __O  uint32_t RESTART             : 1;
    __IO uint32_t MODE                : 2;
    __IO uint32_t EDGE                : 2;
    __IO uint32_t GPIO_SRC            : 5;
         uint32_t RESERVED0           : 3;
    __IO uint32_t DEBOUNCE            : 3;
    __IO uint32_t CAP_FMT             : 1;
    __IO uint32_t PREDIVL             : 5;
    __IO uint32_t CAP_POL             : 1;
    __IO uint32_t CAP_START           : 1;
    __IO uint32_t PAUSE               : 1;
    __IO uint32_t CAP_SINGLE          : 1;
         uint32_t RESERVED1           : 3;
}DEV_TIMER_n_CTL_Field;
/****DEV_TIMERn_CTL end****/

/***********************************n_LEN***********************************/
typedef struct{
    __IO uint32_t LENGTH              : 16;
         uint32_t RESERVED0           : 16;
}DEV_TIMER_n_LEN_Field;
/****DEV_TIMERn_LEN end****/

/***********************************n_VAL***********************************/
typedef struct{
    __I  uint32_t VALUE               : 16;
         uint32_t RESERVED0           : 16;
}DEV_TIMER_n_VAL_Field;
/****DEV_TIMERn_VAL end****/

/***********************************n_CAP***********************************/
typedef struct{
    __I  uint32_t VALUE               : 16;
         uint32_t RESERVED0           : 15;
    __I  uint32_t POL                 : 1;
}DEV_TIMER_n_CAP_Field;
/****DEV_TIMERn_CAP end****/

/***********************************TIMER register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    CTL;                                     /* 0x20    Timer0 Control */
        DEV_TIMER_n_CTL_Field    CTL_f;
    };
    union
    {
        __IO    uint32_t    LEN;                                     /* 0x24    Timer0 Length */
        DEV_TIMER_n_LEN_Field    LEN_f;
    };
    union
    {
        __I     uint32_t    VAL;                                     /* 0x28    Timer0 Current Value */
        DEV_TIMER_n_VAL_Field    VAL_f;
    };
    union
    {
        __I     uint32_t    CAP;                                     /* 0x2c    Timer0 Capture Value */
        DEV_TIMER_n_CAP_Field    CAP_f;
    };
    uint32_t    RESERVED0[4];
}TIMER_RegDef_f;
/****TIMER end****/

/***********************************DEV_TIMER register***********************************/
typedef struct{
    uint32_t    RESERVED0;
    union
    {
        __IO    uint32_t    IE;                                      /* 0x4    Timer Interrupt Enable */
        DEV_TIMER_IE_Field    IE_f;
    };
    union
    {
        __IO    uint32_t    PD;                                      /* 0x8    Timer Interrupt Pending */
        DEV_TIMER_PD_Field    PD_f;
    };
    uint32_t    RESERVED1[5];
    union
    {
        TIMER_RegDef_f    TIMER[2];                                /* 0x20    Timer0 Control */
    };
}DEV_TIMER_RegDef_f;
/****DEV_TIMER end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
