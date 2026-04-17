#ifndef __DEV_CMU_FIELD_H__
#define __DEV_CMU_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************CLKEN0***********************************/
typedef struct{
    __IO uint32_t DMA                 : 1;
    __IO uint32_t GPIO                : 1;
    __IO uint32_t EFUSE               : 1;
    __IO uint32_t ASU                 : 1;
    __IO uint32_t EINT                : 1;
    __IO uint32_t TIMER               : 1;
    __IO uint32_t TICK                : 1;
    __IO uint32_t SPI0                : 1;
    __IO uint32_t SPI1                : 1;
    __IO uint32_t UART0               : 1;
    __IO uint32_t UART1               : 1;
    __IO uint32_t UART2               : 1;
    __IO uint32_t I2C0                : 1;
    __IO uint32_t I2C1                : 1;
    __IO uint32_t ASI0                : 1;
    __IO uint32_t ASI1                : 1;
    __IO uint32_t IRRX                : 1;
    __IO uint32_t IRTX                : 1;
    __IO uint32_t PWM                 : 1;
    __IO uint32_t SDC0                : 1;
    __IO uint32_t SDC1                : 1;
    __IO uint32_t GPADC               : 1;
    __IO uint32_t ADC                 : 1;
    __IO uint32_t ADC2                : 1;
    __IO uint32_t SRC                 : 1;
    __IO uint32_t NPU                 : 1;
    __IO uint32_t USB                 : 1;
    __IO uint32_t AON                 : 1;
    __IO uint32_t CAMERA              : 1;
    __IO uint32_t UART3               : 1;
    __IO uint32_t MPU                 : 1;
    __IO uint32_t DSM                 : 1;
}DEV_CMU_CLKEN0_Field;
/****DEV_CMUCLKEN0 end****/

/***********************************CLKEN1***********************************/
typedef struct{
    __IO uint32_t CPU                 : 1;
    __IO uint32_t SYS                 : 1;
    __IO uint32_t NOR                 : 1;
    __IO uint32_t CACHE               : 1;
    __IO uint32_t MEM0                : 1;
    __IO uint32_t MEM1                : 1;
    __IO uint32_t MEM2                : 1;
    __IO uint32_t MEM3                : 1;
    __IO uint32_t MEM4                : 1;
    __IO uint32_t MEM5                : 1;
    __IO uint32_t MEM6                : 1;
    __IO uint32_t MEM7                : 1;
    __IO uint32_t DEV                 : 1;
    __IO uint32_t HST                 : 1;
    __IO uint32_t MEM                 : 1;
    __IO uint32_t PSRAM               : 1;
         uint32_t RESERVED0           : 16;
}DEV_CMU_CLKEN1_Field;
/****DEV_CMUCLKEN1 end****/

/***********************************SYSCLK***********************************/
typedef struct{
    __IO uint32_t SEL                 : 2;
         uint32_t RESERVED0           : 2;
    __IO uint32_t DIV                 : 3;
         uint32_t RESERVED1           : 25;
}DEV_CMU_SYSCLK_Field;
/****DEV_CMUSYSCLK end****/

/***********************************EFUSECLK***********************************/
typedef struct{
    __IO uint32_t SEL                 : 1;
         uint32_t RESERVED0           : 31;
}DEV_CMU_EFUSECLK_Field;
/****DEV_CMUEFUSECLK end****/

/***********************************SPInCLK***********************************/
typedef struct{
    __IO uint32_t SEL                 : 2;
         uint32_t RESERVED0           : 2;
    __IO uint32_t DIV                 : 8;
         uint32_t RESERVED1           : 20;
}DEV_CMU_SPInCLK_Field;
/****DEV_CMUSPInCLK end****/

/***********************************I2CnCLK***********************************/
typedef struct{
    __IO uint32_t SEL                 : 1;
         uint32_t RESERVED0           : 31;
}DEV_CMU_I2CnCLK_Field;
/****DEV_CMUI2CnCLK end****/

/***********************************UARTnCLK***********************************/
typedef struct{
    __IO uint32_t SEL                 : 1;
         uint32_t RESERVED0           : 31;
}DEV_CMU_UARTnCLK_Field;
/****DEV_CMUUARTnCLK end****/

/***********************************NORCLK***********************************/
typedef struct{
         uint32_t RESERVED0           : 4;
    __IO uint32_t DIV                 : 3;
         uint32_t RESERVED1           : 25;
}DEV_CMU_NORCLK_Field;
/****DEV_CMUNORCLK end****/

/***********************************PWMnCLK***********************************/
typedef struct{
    __IO uint32_t EN                  : 1;
    __IO uint32_t SEL                 : 2;
         uint32_t RESERVED0           : 1;
    __IO uint32_t DIV                 : 13;
    __IO uint32_t DUTY_MODE           : 1;
    __IO uint32_t DUTY_VAL            : 13;
    __IO uint32_t RST                 : 1;
}DEV_CMU_PWMnCLK_Field;
/****DEV_CMUPWMnCLK end****/

/***********************************TIMERnCLK***********************************/
typedef struct{
    __IO uint32_t EN                  : 1;
    __IO uint32_t SEL                 : 3;
         uint32_t RESERVED0           : 28;
}DEV_CMU_TIMERnCLK_Field;
/****DEV_CMUTIMERnCLK end****/

/***********************************TICKCLK***********************************/
typedef struct{
    __IO uint32_t SEL                 : 3;
         uint32_t RESERVED0           : 1;
    __IO uint32_t DIV                 : 1;
         uint32_t RESERVED1           : 27;
}DEV_CMU_TICKCLK_Field;
/****DEV_CMUTICKCLK end****/

/***********************************DSMCLK***********************************/
typedef struct{
    __IO uint32_t SEL                 : 1;
         uint32_t RESERVED0           : 3;
    __IO uint32_t DIV                 : 5;
         uint32_t RESERVED1           : 23;
}DEV_CMU_DSMCLK_Field;
/****DEV_CMUDSMCLK end****/

/***********************************GPADCCLK***********************************/
typedef struct{
    __IO uint32_t SEL                 : 1;
         uint32_t RESERVED0           : 3;
    __IO uint32_t DIV                 : 8;
         uint32_t RESERVED1           : 20;
}DEV_CMU_GPADCCLK_Field;
/****DEV_CMUGPADCCLK end****/

/***********************************DBGCTL***********************************/
typedef struct{
    __IO uint32_t SEL                 : 7;
         uint32_t RESERVED0           : 1;
    __IO uint32_t DIV                 : 3;
         uint32_t RESERVED1           : 21;
}DEV_CMU_DBGCTL_Field;
/****DEV_CMUDBGCTL end****/

/***********************************TESTCTL***********************************/
typedef struct{
    __IO uint32_t OSC_PMU             : 1;
    __IO uint32_t OSC_AUDIO           : 1;
    __IO uint32_t OSC_CORE            : 1;
    __IO uint32_t EXT_CLK             : 1;
         uint32_t RESERVED0           : 1;
    __IO uint32_t TEST_EN             : 1;
         uint32_t RESERVED1           : 23;
}DEV_CMU_TESTCTL_Field;
/****DEV_CMUTESTCTL end****/

/***********************************DEV_CMU register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    CLKEN0;                                  /* 0x0    Clock Enable */
        DEV_CMU_CLKEN0_Field    CLKEN0_f;
    };
    union
    {
        __IO    uint32_t    CLKEN1;                                  /* 0x4    Clock Enable */
        DEV_CMU_CLKEN1_Field    CLKEN1_f;
    };
    uint32_t    RESERVED0[2];
    union
    {
        __IO    uint32_t    SYSCLK;                                  /* 0x10    System Clock */
        DEV_CMU_SYSCLK_Field    SYSCLK_f;
    };
    uint32_t    RESERVED1[2];
    union
    {
        __IO    uint32_t    EFUSECLK;                                /* 0x1c    EFUSE Clock */
        DEV_CMU_EFUSECLK_Field    EFUSECLK_f;
    };
    union
    {
        __IO    uint32_t    SPInCLK[2];                              /* 0x20    SPI0 Clock */
        DEV_CMU_SPInCLK_Field    SPInCLK_f[2];
    };
    union
    {
        __IO    uint32_t    I2CnCLK;                                 /* 0x28    I2C0 Clock */
        DEV_CMU_I2CnCLK_Field    I2CnCLK_f;
    };
    uint32_t    RESERVED2;
    union
    {
        __IO    uint32_t    UARTnCLK[2];                             /* 0x30    UART0 Clock */
        DEV_CMU_UARTnCLK_Field    UARTnCLK_f[2];
    };
    uint32_t    RESERVED3;
    union
    {
        __IO    uint32_t    NORCLK;                                  /* 0x3c    NOR0 Clock */
        DEV_CMU_NORCLK_Field    NORCLK_f;
    };
    union
    {
        __IO    uint32_t    PWMnCLK[4];                              /* 0x40    PWM0 Clock */
        DEV_CMU_PWMnCLK_Field    PWMnCLK_f[4];
    };
    uint32_t    RESERVED4[4];
    union
    {
        __IO    uint32_t    TIMERnCLK[2];                            /* 0x60    Timer0 Clock */
        DEV_CMU_TIMERnCLK_Field    TIMERnCLK_f[2];
    };
    uint32_t    RESERVED5[8];
    union
    {
        __IO    uint32_t    TICKCLK;                                 /* 0x88    TICK Clock */
        DEV_CMU_TICKCLK_Field    TICKCLK_f;
    };
    uint32_t    RESERVED6[8];
    union
    {
        __IO    uint32_t    DSMCLK;                                  /* 0xac    DSM Clock */
        DEV_CMU_DSMCLK_Field    DSMCLK_f;
    };
    union
    {
        __IO    uint32_t    GPADCCLK;                                /* 0xb0    GPADC Clock */
        DEV_CMU_GPADCCLK_Field    GPADCCLK_f;
    };
    uint32_t    RESERVED7[17];
    union
    {
        __IO    uint32_t    DBGCTL;                                  /* 0xf8    Debug Control */
        DEV_CMU_DBGCTL_Field    DBGCTL_f;
    };
    union
    {
        __IO    uint32_t    TESTCTL;                                 /* 0xfc    Test Control */
        DEV_CMU_TESTCTL_Field    TESTCTL_f;
    };
}DEV_CMU_RegDef_f;
/****DEV_CMU end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
