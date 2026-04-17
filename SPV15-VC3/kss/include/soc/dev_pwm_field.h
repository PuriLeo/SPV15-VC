#ifndef __DEV_PWM_FIELD_H__
#define __DEV_PWM_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************DutyMode_n_CTL***********************************/
typedef struct{
    __IO uint32_t EN                  : 1;
    __IO uint32_t MODE                : 2;
    __IO uint32_t PWM_OE              : 1;
    __IO uint32_t PWM_IDP             : 1;
         uint32_t RESERVED0           : 3;
    __IO uint32_t LEN                 : 8;
    __IO uint32_t DUTY                : 9;
    __IO uint32_t CLK_OUT             : 1;
    __IO uint32_t NUM                 : 6;
}DEV_PWM_DutyMode_n_CTL_Field;
/****DEV_PWMDutyMode_n_CTL end****/

/***********************************BreathMode_n_CTL***********************************/
typedef struct{
    __IO uint32_t EN                  : 1;
    __IO uint32_t MODE                : 2;
    __IO uint32_t PWM_OE              : 1;
    __IO uint32_t PWM_IDP             : 1;
    __IO uint32_t QNUM                : 4;
         uint32_t RESERVED0           : 7;
    __IO uint32_t LNUM                : 8;
    __IO uint32_t HNUM                : 8;
}DEV_PWM_BreathMode_n_CTL_Field;
/****DEV_PWMBreathMode_n_CTL end****/

/***********************************SoftMode_n_CTL***********************************/
typedef struct{
    __IO uint32_t EN                  : 1;
    __IO uint32_t MODE                : 2;
    __IO uint32_t PWM_OE              : 1;
    __IO uint32_t WIDTH               : 4;
    __IO uint32_t RPT                 : 4;
    __IO uint32_t FMT                 : 2;
    __IO uint32_t FIFO_CONT           : 1;
    __IO uint32_t LEN                 : 1;
    __IO uint32_t FIFO_THR            : 4;
         uint32_t RESERVED0           : 1;
    __IO uint32_t FIFO_RST            : 1;
    __IO uint32_t OUT_FMT             : 2;
    __IO uint32_t SGN_FMT             : 1;
    __IO uint32_t CLK_OUT             : 1;
    __IO uint32_t MOD_OUT             : 1;
         uint32_t RESERVED1           : 1;
    __IO uint32_t OUT_VAL             : 2;
         uint32_t RESERVED2           : 1;
    __O  uint32_t OUT_SET             : 1;
}DEV_PWM_SoftMode_n_CTL_Field;
/****DEV_PWMSoftMode_n_CTL end****/

/***********************************PDMMode_n_CTL***********************************/
typedef struct{
    __IO uint32_t EN                  : 1;
    __IO uint32_t MODE                : 2;
    __IO uint32_t PWM_OE              : 1;
    __IO uint32_t PWM_IDP             : 1;
         uint32_t RESERVED0           : 9;
    __IO uint32_t FIFO_CONT           : 1;
         uint32_t RESERVED1           : 1;
    __IO uint32_t FIFO_THR            : 5;
    __IO uint32_t FIFO_RST            : 1;
         uint32_t RESERVED2           : 1;
    __IO uint32_t CLK_OUT             : 1;
         uint32_t RESERVED3           : 6;
}DEV_PWM_PDMMode_n_CTL_Field;
/****DEV_PWMPDMMode_n_CTL end****/

/***********************************0_TX_DAT***********************************/
typedef struct{
    __O  uint32_t DATA                : 32;
}DEV_PWM_0_TX_DAT_Field;
/****DEV_PWM0_TX_DAT end****/

/***********************************0_STA***********************************/
typedef struct{
    __I  uint32_t FULL                : 1;
    __I  uint32_t EMPTY               : 1;
    __I  uint32_t WLEVEL              : 4;
         uint32_t RESERVED0           : 26;
}DEV_PWM_0_STA_Field;
/****DEV_PWM0_STA end****/

/***********************************PD***********************************/
typedef struct{
    __IO uint32_t PWM_END             : 4;
         uint32_t RESERVED0           : 4;
    __IO uint32_t BTH_END             : 4;
         uint32_t RESERVED1           : 4;
    __IO uint32_t FIFO0_THR           : 1;
    __IO uint32_t FIFO0_OF            : 1;
    __IO uint32_t FIFO0_UF            : 1;
         uint32_t RESERVED2           : 4;
    __IO uint32_t DAT0_END            : 1;
         uint32_t RESERVED3           : 2;
         uint32_t RESERVED4           : 6;
}DEV_PWM_PD_Field;
/****DEV_PWMPD end****/

/***********************************IE***********************************/
typedef struct{
    __IO uint32_t PWM_END             : 4;
         uint32_t RESERVED0           : 4;
    __IO uint32_t BTH_END             : 4;
         uint32_t RESERVED1           : 4;
    __IO uint32_t FIFO0_THR           : 1;
    __IO uint32_t FIFO0_OF            : 1;
    __IO uint32_t FIFO0_UF            : 1;
         uint32_t RESERVED2           : 4;
    __IO uint32_t DAT0_END            : 1;
         uint32_t RESERVED3           : 2;
         uint32_t RESERVED4           : 2;
    __IO uint32_t DMA0_EN             : 1;
         uint32_t RESERVED5           : 3;
}DEV_PWM_IE_Field;
/****DEV_PWMIE end****/

/***********************************EN***********************************/
typedef struct{
    __IO uint32_t PWM0_EN             : 1;
    __IO uint32_t PWM0_OE             : 1;
    __IO uint32_t PWM1_EN             : 1;
    __IO uint32_t PWM1_OE             : 1;
    __IO uint32_t PWM2_EN             : 1;
    __IO uint32_t PWM2_OE             : 1;
    __IO uint32_t PWM3_EN             : 1;
    __IO uint32_t PWM3_OE             : 1;
         uint32_t RESERVED0           : 8;
    __O  uint32_t PWM0_WE             : 1;
    __O  uint32_t PWM1_WE             : 1;
    __O  uint32_t PWM2_WE             : 1;
    __O  uint32_t PWM3_WE             : 1;
         uint32_t RESERVED1           : 12;
}DEV_PWM_EN_Field;
/****DEV_PWMEN end****/

/***********************************DEV_PWM register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    CTL[4];                                  /* 0x0    PWM0 Control */
        DEV_PWM_DutyMode_n_CTL_Field    DutyModeCTL_f[4];
        DEV_PWM_BreathMode_n_CTL_Field    BreathModeCTL_f[4];
        DEV_PWM_SoftMode_n_CTL_Field    SoftModeCTL_f[4];
        DEV_PWM_PDMMode_n_CTL_Field    PDMModeCTL_f[4];
    };
    uint32_t    RESERVED0[4];
    union
    {
        __O     uint32_t    PWM0_TX_DAT;                             /* 0x20    FIFO Write Data */
        DEV_PWM_0_TX_DAT_Field    PWM0_TX_DAT_f;
    };
    union
    {
        __I     uint32_t    PWM0_STA;                                /* 0x24    FIFO Status */
        DEV_PWM_0_STA_Field    PWM0_STA_f;
    };
    uint32_t    RESERVED1[6];
    union
    {
        __IO    uint32_t    PD;                                      /* 0x40    PWM Pending */
        DEV_PWM_PD_Field    PD_f;
    };
    union
    {
        __IO    uint32_t    IE;                                      /* 0x44    PWM Interrupt Enable */
        DEV_PWM_IE_Field    IE_f;
    };
    union
    {
        __IO    uint32_t    EN;                                      /* 0x48    PWM Enable */
        DEV_PWM_EN_Field    EN_f;
    };
}DEV_PWM_RegDef_f;
/****DEV_PWM end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
