#ifndef __DEV_GPADC_FIELD_H__
#define __DEV_GPADC_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************CTL***********************************/
typedef struct{
    __IO uint32_t SAMPLE_RUN          : 1;
    __IO uint32_t GPADC_EN            : 1;
    __IO uint32_t TOUCH_EN            : 1;
         uint32_t RESERVED0           : 17;
    __IO uint32_t TIMER_EN            : 1;
    __IO uint32_t TIMER_SEL           : 1;
         uint32_t RESERVED1           : 1;
    __IO uint32_t DRQ_EN              : 1;
    __IO uint32_t TOUCH_CYCLE         : 4;
         uint32_t RESERVED2           : 2;
    __IO uint32_t GPADC_SH_TSEL       : 1;
    __IO uint32_t DBG_EN              : 1;
}DEV_GPADC_CTL_Field;
/****DEV_GPADCCTL end****/

/***********************************SEL***********************************/
typedef struct{
    __IO uint32_t GPADC_CHN_SEL       : 12;
         uint32_t RESERVED0           : 4;
    __IO uint32_t TOUCH_CHN_SEL       : 9;
         uint32_t RESERVED1           : 7;
}DEV_GPADC_SEL_Field;
/****DEV_GPADCSEL end****/

/***********************************IE***********************************/
typedef struct{
    __IO uint32_t DAT_END_IE          : 1;
    __IO uint32_t MAX_IE              : 1;
    __IO uint32_t TOUT_IE             : 1;
    __IO uint32_t TOUCH_IE            : 1;
         uint32_t RESERVED0           : 28;
}DEV_GPADC_IE_Field;
/****DEV_GPADCIE end****/

/***********************************PD***********************************/
typedef struct{
    __IO uint32_t DAT_END_PD          : 1;
    __IO uint32_t MAX_PD              : 1;
    __IO uint32_t TOUT_PD             : 1;
    __IO uint32_t TOUCH_PD            : 1;
         uint32_t RESERVED0           : 28;
}DEV_GPADC_PD_Field;
/****DEV_GPADCPD end****/

/***********************************DAT***********************************/
typedef struct{
    __I  uint32_t GPADC_DAT           : 16;
         uint32_t RESERVED0           : 16;
}DEV_GPADC_DAT_Field;
/****DEV_GPADCDAT end****/

/***********************************DEV_GPADC register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    CTL;                                     /* 0x0    GPADC control register */
        DEV_GPADC_CTL_Field    CTL_f;
    };
    union
    {
        __IO    uint32_t    SEL;                                     /* 0x4    GPADC channel select */
        DEV_GPADC_SEL_Field    SEL_f;
    };
    union
    {
        __IO    uint32_t    IE;                                      /* 0x8    GPADC interrupt enable */
        DEV_GPADC_IE_Field    IE_f;
    };
    union
    {
        __IO    uint32_t    PD;                                      /* 0xc    GPADC pending */
        DEV_GPADC_PD_Field    PD_f;
    };
    union
    {
        __I     uint32_t    DAT;                                     /* 0x10    GPADC channel result data */
        DEV_GPADC_DAT_Field    DAT_f;
    };
}DEV_GPADC_RegDef_f;
/****DEV_GPADC end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
