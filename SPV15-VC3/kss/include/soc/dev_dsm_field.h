#ifndef __DEV_DSM_FIELD_H__
#define __DEV_DSM_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************CFG***********************************/
typedef struct{
         uint32_t RESERVED0           : 1;
    __IO uint32_t PA_MODE             : 1;
    __IO uint32_t OSR_SEL             : 2;
    __IO uint32_t PWM_SEL             : 1;
    __IO uint32_t SDM_TYPE            : 2;
    __IO uint32_t NONSTOP_EN          : 1;
    __IO uint32_t RAM_INIT            : 1;
         uint32_t RESERVED1           : 11;
    __IO uint32_t DSMP_DLY            : 2;
         uint32_t RESERVED2           : 2;
    __IO uint32_t DSMN_DLY            : 2;
         uint32_t RESERVED3           : 6;
}DEV_DSM_CFG_Field;
/****DEV_DSMCFG end****/

/***********************************IE***********************************/
typedef struct{
    __IO uint32_t FIFO_DMA_EN         : 1;
    __IO uint32_t FIFO_EPT_IE         : 1;
    __IO uint32_t FIFO_FUL_IE         : 1;
    __IO uint32_t FIFO_UDF_IE         : 1;
    __IO uint32_t FIFO_OVF_IE         : 1;
         uint32_t RESERVED0           : 1;
         uint32_t RESERVED1           : 26;
}DEV_DSM_IE_Field;
/****DEV_DSMIE end****/

/***********************************PD***********************************/
typedef struct{
         uint32_t RESERVED0           : 1;
    __IO uint32_t FIFO_EPT_PD         : 1;
    __IO uint32_t FIFO_FUL_PD         : 1;
    __IO uint32_t FIFO_UDF_PD         : 1;
    __IO uint32_t FIFO_OVF_PD         : 1;
         uint32_t RESERVED1           : 1;
         uint32_t RESERVED2           : 26;
}DEV_DSM_PD_Field;
/****DEV_DSMPD end****/

/***********************************STA***********************************/
typedef struct{
    __I  uint32_t FIFO_WLVL           : 4;
    __I  uint32_t FIFO_EPT            : 1;
    __I  uint32_t FIFO_FUL            : 1;
         uint32_t RESERVED0           : 26;
}DEV_DSM_STA_Field;
/****DEV_DSMSTA end****/

/***********************************WFIFO***********************************/
typedef struct{
    __O  uint32_t DSM_WFIFO           : 16;
         uint32_t RESERVED0           : 16;
}DEV_DSM_WFIFO_Field;
/****DEV_DSMWFIFO end****/

/***********************************DEV_DSM register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    CFG;                                     /* 0x0    DSM configuration register */
        DEV_DSM_CFG_Field    CFG_f;
    };
    union
    {
        __IO    uint32_t    IE;                                      /* 0x4    DSM interrupt enable register */
        DEV_DSM_IE_Field    IE_f;
    };
    union
    {
        __IO    uint32_t    PD;                                      /* 0x8    DSM pending register */
        DEV_DSM_PD_Field    PD_f;
    };
    union
    {
        __I     uint32_t    STA;                                     /* 0xc    DSM status register */
        DEV_DSM_STA_Field    STA_f;
    };
    union
    {
        __IO    uint32_t    WFIFO;                                   /* 0x10    DSM receive FIFO */
        DEV_DSM_WFIFO_Field    WFIFO_f;
    };
}DEV_DSM_RegDef_f;
/****DEV_DSM end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
