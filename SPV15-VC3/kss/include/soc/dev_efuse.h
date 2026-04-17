#ifndef __DEV_EFUSE_H__
#define __DEV_EFUSE_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************EFUSE_PSW***********************************/
#define DEV_EFUSE_PSW_KEY_MASK                                  (0xffffffffUL<<0)
/****EFUSE_PSW end****/


/***********************************EFUSE_ADR***********************************/
#define DEV_EFUSE_ADR_ADDR_MASK                                 (0xffUL<<0)
/****EFUSE_ADR end****/


/***********************************EFUSE_CMD***********************************/
#define DEV_EFUSE_CMD_VDDQ_EN_MASK                              (0x3UL<<4)
#define DEV_EFUSE_CMD_EFUSEREAD                                 (0x0UL<<1)
#define DEV_EFUSE_CMD_EFUSELOAD                                 (0x1UL<<1)
#define DEV_EFUSE_CMD_EFUSEPROGRAM                              (0x2UL<<1)
#define DEV_EFUSE_CMD_MASK                                      (0x3UL<<1)
#define DEV_EFUSE_CMD_RUN                                       (0x1UL<<0)
/****EFUSE_CMD end****/


/***********************************EFUSE_TIM***********************************/
#define DEV_EFUSE_TIM_PROG_STOB_MASK                            (0xffUL<<8)
#define DEV_EFUSE_TIM_PROG_ADDR_MASK                            (0xfUL<<4)
#define DEV_EFUSE_TIM_READ_STOB_MASK                            (0x3UL<<2)
#define DEV_EFUSE_TIM_READ_ADDR_MASK                            (0x3UL<<0)
/****EFUSE_TIM end****/


/***********************************EFUSE_VALUE0***********************************/
#define DEV_EFUSE_VALUE0_DATA_MASK                              (0xffffffffUL<<0)
/****EFUSE_VALUE0 end****/


/***********************************EFUSE_VALUE1***********************************/
#define DEV_EFUSE_VALUE1_DATA_MASK                              (0xffffffffUL<<0)
/****EFUSE_VALUE1 end****/


/***********************************EFUSE_VALUE2***********************************/
#define DEV_EFUSE_VALUE2_DATA_MASK                              (0xffffffffUL<<0)
/****EFUSE_VALUE2 end****/


/***********************************EFUSE_VALUE3***********************************/
#define DEV_EFUSE_VALUE3_DATA_MASK                              (0xffffffffUL<<0)
/****EFUSE_VALUE3 end****/


/***********************************EFUSE_VALUE4***********************************/
#define DEV_EFUSE_VALUE4_DATA_MASK                              (0xffffffffUL<<0)
/****EFUSE_VALUE4 end****/


/***********************************EFUSE_VALUE5***********************************/
#define DEV_EFUSE_VALUE5_DATA_MASK                              (0xffffffffUL<<0)
/****EFUSE_VALUE5 end****/


/***********************************EFUSE_VALUE6***********************************/
#define DEV_EFUSE_VALUE6_DATA_MASK                              (0xffffffffUL<<0)
/****EFUSE_VALUE6 end****/


/***********************************EFUSE_VALUE7***********************************/
#define DEV_EFUSE_VALUE7_DATA_MASK                              (0xffffffffUL<<0)
/****EFUSE_VALUE7 end****/


/***********************************EFUSE_PD***********************************/
#define DEV_EFUSE_PD_EFUSE_INI                                  (0x1UL<<2)
#define DEV_EFUSE_PD_EFUSE_END                                  (0x1UL<<1)
#define DEV_EFUSE_PD_BUSY                                       (0x1UL<<0)
/****EFUSE_PD end****/


/***********************************DEV_EFUSE register***********************************/
typedef struct{
    __O     uint32_t    PSW;                                     /* 0x0    Efuse Password */
    __IO    uint32_t    ADR;                                     /* 0x4    Efuse Program Address */
    __IO    uint32_t    CMD;                                     /* 0x8    Efuse Command */
    __IO    uint32_t    TIM;                                     /* 0xc    Efuse Timing */
            uint32_t    RESERVED0[4];
    __IO    uint32_t    VALUE0;                                  /* 0x20    Efuse Data[31:0] */
    __IO    uint32_t    VALUE1;                                  /* 0x24    Efuse Data[63:32] */
    __IO    uint32_t    VALUE2;                                  /* 0x28    Efuse Data[95:64] */
    __IO    uint32_t    VALUE3;                                  /* 0x2c    Efuse Data[127:96] */
    __IO    uint32_t    VALUE4;                                  /* 0x30    Efuse Data[159:128] */
    __IO    uint32_t    VALUE5;                                  /* 0x34    Efuse Data[191:160] */
    __IO    uint32_t    VALUE6;                                  /* 0x38    Efuse Data[223:192] */
    __IO    uint32_t    VALUE7;                                  /* 0x3c    Efuse Data[255:224] */
    __IO    uint32_t    PD;                                      /* 0x40    Efuse Pending */
}DEV_EFUSE_RegDef;
/****DEV_EFUSE end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
