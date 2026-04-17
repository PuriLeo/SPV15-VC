#ifndef __DEV_EFUSE_FIELD_H__
#define __DEV_EFUSE_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************PSW***********************************/
typedef struct{
    __O  uint32_t KEY                 : 32;
}DEV_EFUSE_PSW_Field;
/****DEV_EFUSEPSW end****/

/***********************************ADR***********************************/
typedef struct{
    __IO uint32_t ADDR                : 8;
         uint32_t RESERVED0           : 24;
}DEV_EFUSE_ADR_Field;
/****DEV_EFUSEADR end****/

/***********************************CMD***********************************/
typedef struct{
    __IO uint32_t RUN                 : 1;
    __IO uint32_t CMD                 : 2;
         uint32_t RESERVED0           : 1;
    __IO uint32_t VDDQ_EN             : 2;
         uint32_t RESERVED1           : 26;
}DEV_EFUSE_CMD_Field;
/****DEV_EFUSECMD end****/

/***********************************TIM***********************************/
typedef struct{
    __IO uint32_t READ_ADDR           : 2;
    __IO uint32_t READ_STOB           : 2;
    __IO uint32_t PROG_ADDR           : 4;
    __IO uint32_t PROG_STOB           : 8;
         uint32_t RESERVED0           : 16;
}DEV_EFUSE_TIM_Field;
/****DEV_EFUSETIM end****/

/***********************************VALUE0***********************************/
typedef struct{
    __IO uint32_t DATA                : 32;
}DEV_EFUSE_VALUE0_Field;
/****DEV_EFUSEVALUE0 end****/

/***********************************VALUE1***********************************/
typedef struct{
    __IO uint32_t DATA                : 32;
}DEV_EFUSE_VALUE1_Field;
/****DEV_EFUSEVALUE1 end****/

/***********************************VALUE2***********************************/
typedef struct{
    __IO uint32_t DATA                : 32;
}DEV_EFUSE_VALUE2_Field;
/****DEV_EFUSEVALUE2 end****/

/***********************************VALUE3***********************************/
typedef struct{
    __IO uint32_t DATA                : 32;
}DEV_EFUSE_VALUE3_Field;
/****DEV_EFUSEVALUE3 end****/

/***********************************VALUE4***********************************/
typedef struct{
    __IO uint32_t DATA                : 32;
}DEV_EFUSE_VALUE4_Field;
/****DEV_EFUSEVALUE4 end****/

/***********************************VALUE5***********************************/
typedef struct{
    __IO uint32_t DATA                : 32;
}DEV_EFUSE_VALUE5_Field;
/****DEV_EFUSEVALUE5 end****/

/***********************************VALUE6***********************************/
typedef struct{
    __IO uint32_t DATA                : 32;
}DEV_EFUSE_VALUE6_Field;
/****DEV_EFUSEVALUE6 end****/

/***********************************VALUE7***********************************/
typedef struct{
    __IO uint32_t DATA                : 32;
}DEV_EFUSE_VALUE7_Field;
/****DEV_EFUSEVALUE7 end****/

/***********************************PD***********************************/
typedef struct{
    __IO uint32_t BUSY                : 1;
    __IO uint32_t EFUSE_END           : 1;
    __IO uint32_t EFUSE_INI           : 1;
         uint32_t RESERVED0           : 29;
}DEV_EFUSE_PD_Field;
/****DEV_EFUSEPD end****/

/***********************************DEV_EFUSE register***********************************/
typedef struct{
    union
    {
        __O     uint32_t    PSW;                                     /* 0x0    Efuse Password */
        DEV_EFUSE_PSW_Field    PSW_f;
    };
    union
    {
        __IO    uint32_t    ADR;                                     /* 0x4    Efuse Program Address */
        DEV_EFUSE_ADR_Field    ADR_f;
    };
    union
    {
        __IO    uint32_t    CMD;                                     /* 0x8    Efuse Command */
        DEV_EFUSE_CMD_Field    CMD_f;
    };
    union
    {
        __IO    uint32_t    TIM;                                     /* 0xc    Efuse Timing */
        DEV_EFUSE_TIM_Field    TIM_f;
    };
    uint32_t    RESERVED0[4];
    union
    {
        __IO    uint32_t    VALUE0;                                  /* 0x20    Efuse Data[31:0] */
        DEV_EFUSE_VALUE0_Field    VALUE0_f;
    };
    union
    {
        __IO    uint32_t    VALUE1;                                  /* 0x24    Efuse Data[63:32] */
        DEV_EFUSE_VALUE1_Field    VALUE1_f;
    };
    union
    {
        __IO    uint32_t    VALUE2;                                  /* 0x28    Efuse Data[95:64] */
        DEV_EFUSE_VALUE2_Field    VALUE2_f;
    };
    union
    {
        __IO    uint32_t    VALUE3;                                  /* 0x2c    Efuse Data[127:96] */
        DEV_EFUSE_VALUE3_Field    VALUE3_f;
    };
    union
    {
        __IO    uint32_t    VALUE4;                                  /* 0x30    Efuse Data[159:128] */
        DEV_EFUSE_VALUE4_Field    VALUE4_f;
    };
    union
    {
        __IO    uint32_t    VALUE5;                                  /* 0x34    Efuse Data[191:160] */
        DEV_EFUSE_VALUE5_Field    VALUE5_f;
    };
    union
    {
        __IO    uint32_t    VALUE6;                                  /* 0x38    Efuse Data[223:192] */
        DEV_EFUSE_VALUE6_Field    VALUE6_f;
    };
    union
    {
        __IO    uint32_t    VALUE7;                                  /* 0x3c    Efuse Data[255:224] */
        DEV_EFUSE_VALUE7_Field    VALUE7_f;
    };
    union
    {
        __IO    uint32_t    PD;                                      /* 0x40    Efuse Pending */
        DEV_EFUSE_PD_Field    PD_f;
    };
}DEV_EFUSE_RegDef_f;
/****DEV_EFUSE end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
