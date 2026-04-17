#ifndef __DEV_GPIO_FIELD_H__
#define __DEV_GPIO_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************n_CTL***********************************/
typedef struct{
    __IO uint32_t MFP                 : 4;
    __IO uint32_t OE                  : 1;
    __IO uint32_t IE                  : 1;
    __IO uint32_t PU                  : 1;
    __IO uint32_t PD                  : 1;
         uint32_t RESERVED0           : 1;
    __IO uint32_t O                   : 1;
    __IO uint32_t LB                  : 1;
         uint32_t RESERVED1           : 1;
    __IO uint32_t DS                  : 1;
    __IO uint32_t OV                  : 1;
    __IO uint32_t IV                  : 1;
    __IO uint32_t AE2                 : 1;
         uint32_t RESERVED2           : 16;
}DEV_GPIO_n_CTL_Field;
/****DEV_GPIOn_CTL end****/

/***********************************OUT0***********************************/
typedef struct{
    __IO uint32_t OUT                 : 32;
}DEV_GPIO_OUT0_Field;
/****DEV_GPIOOUT0 end****/

/***********************************OUT1***********************************/
typedef struct{
    __IO uint32_t OUT                 : 4;
         uint32_t RESERVED0           : 28;
}DEV_GPIO_OUT1_Field;
/****DEV_GPIOOUT1 end****/

/***********************************IN0***********************************/
typedef struct{
    __I  uint32_t IN                  : 32;
}DEV_GPIO_IN0_Field;
/****DEV_GPIOIN0 end****/

/***********************************IN1***********************************/
typedef struct{
    __I  uint32_t IN                  : 4;
         uint32_t RESERVED0           : 28;
}DEV_GPIO_IN1_Field;
/****DEV_GPIOIN1 end****/

/***********************************PRSTN***********************************/
typedef struct{
         uint32_t RESERVED0           : 8;
    __IO uint32_t EN                  : 1;
    __IO uint32_t PU                  : 1;
         uint32_t RESERVED1           : 22;
}DEV_GPIO_PRSTN_Field;
/****DEV_GPIOPRSTN end****/

/***********************************PTEST***********************************/
typedef struct{
         uint32_t RESERVED0           : 8;
    __IO uint32_t EN                  : 1;
    __IO uint32_t PD                  : 1;
    __IO uint32_t FORCE               : 1;
         uint32_t RESERVED1           : 21;
}DEV_GPIO_PTEST_Field;
/****DEV_GPIOPTEST end****/

/***********************************ECLK***********************************/
typedef struct{
    __IO uint32_t SEL                 : 5;
         uint32_t RESERVED0           : 3;
    __IO uint32_t EN                  : 1;
         uint32_t RESERVED1           : 23;
}DEV_GPIO_ECLK_Field;
/****DEV_GPIOECLK end****/

/***********************************INTCn***********************************/
typedef struct{
    __IO uint32_t SOURCE              : 6;
    __IO uint32_t EVENT               : 3;
         uint32_t RESERVED0           : 23;
}DEV_GPIO_INTCn_Field;
/****DEV_GPIOINTCn end****/

/***********************************INTE0***********************************/
typedef struct{
    __IO uint32_t IE                  : 4;
         uint32_t RESERVED0           : 28;
}DEV_GPIO_INTE0_Field;
/****DEV_GPIOINTE0 end****/

/***********************************PD***********************************/
typedef struct{
    __IO uint32_t PD                  : 4;
         uint32_t RESERVED0           : 28;
}DEV_GPIO_PD_Field;
/****DEV_GPIOPD end****/

/***********************************DBIO_CTL***********************************/
typedef struct{
    __IO uint32_t GRP_SEL             : 6;
         uint32_t RESERVED0           : 1;
    __IO uint32_t BIT_EN              : 1;
    __IO uint32_t BIT_SEL             : 4;
         uint32_t RESERVED1           : 2;
    __IO uint32_t VREF_DBG_EN         : 1;
    __IO uint32_t AIO_DBG_EN          : 1;
    __IO uint32_t AIO_DBG_SEL         : 12;
         uint32_t RESERVED2           : 4;
}DEV_GPIO_DBIO_CTL_Field;
/****DEV_GPIODBIO_CTL end****/

/***********************************DBIO_OE0***********************************/
typedef struct{
    __IO uint32_t OE                  : 32;
}DEV_GPIO_DBIO_OE0_Field;
/****DEV_GPIODBIO_OE0 end****/

/***********************************DBIO_IE0***********************************/
typedef struct{
    __IO uint32_t IE                  : 32;
}DEV_GPIO_DBIO_IE0_Field;
/****DEV_GPIODBIO_IE0 end****/

/***********************************DBIO_OUT0***********************************/
typedef struct{
    __I  uint32_t OUT                 : 32;
}DEV_GPIO_DBIO_OUT0_Field;
/****DEV_GPIODBIO_OUT0 end****/

/***********************************DEV_GPIO register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    CTL[26];                                 /* 0x0    GPIO Control */
        DEV_GPIO_n_CTL_Field    CTL_f[26];
    };
    uint32_t    RESERVED0[38];
    union
    {
        __IO    uint32_t    OUT0;                                    /* 0x100    GPIO Output0 */
        DEV_GPIO_OUT0_Field    OUT0_f;
    };
    union
    {
        __IO    uint32_t    OUT1;                                    /* 0x104    GPIO Output1 */
        DEV_GPIO_OUT1_Field    OUT1_f;
    };
    uint32_t    RESERVED1[2];
    union
    {
        __I     uint32_t    IN0;                                     /* 0x110    GPIO Input0 */
        DEV_GPIO_IN0_Field    IN0_f;
    };
    union
    {
        __I     uint32_t    IN1;                                     /* 0x114    GPIO Input1 */
        DEV_GPIO_IN1_Field    IN1_f;
    };
    uint32_t    RESERVED2[2];
    union
    {
        __IO    uint32_t    PRSTN;                                   /* 0x120    GPIO Pin Reset */
        DEV_GPIO_PRSTN_Field    PRSTN_f;
    };
    union
    {
        __IO    uint32_t    PTEST;                                   /* 0x124    GPIO Pin Test */
        DEV_GPIO_PTEST_Field    PTEST_f;
    };
    union
    {
        __IO    uint32_t    ECLK;                                    /* 0x128    GPIO External Clock */
        DEV_GPIO_ECLK_Field    ECLK_f;
    };
    uint32_t    RESERVED3[53];
    union
    {
        __IO    uint32_t    INTCn[4];                                /* 0x200    GPIO Interrupt Control */
        DEV_GPIO_INTCn_Field    INTCn_f[4];
    };
    uint32_t    RESERVED4[4];
    union
    {
        __IO    uint32_t    INTE0;                                   /* 0x220    GPIO Interrupt Enable */
        DEV_GPIO_INTE0_Field    INTE0_f;
    };
    uint32_t    RESERVED5;
    union
    {
        __IO    uint32_t    PD;                                      /* 0x228    GPIO Pending */
        DEV_GPIO_PD_Field    PD_f;
    };
    uint32_t    RESERVED6[53];
    union
    {
        __IO    uint32_t    DBIO_CTL;                                /* 0x300    Debug IO Control */
        DEV_GPIO_DBIO_CTL_Field    DBIO_CTL_f;
    };
    uint32_t    RESERVED7[3];
    union
    {
        __IO    uint32_t    DBIO_OE0;                                /* 0x310    Debug IO Output Enable */
        DEV_GPIO_DBIO_OE0_Field    DBIO_OE0_f;
    };
    uint32_t    RESERVED8[3];
    union
    {
        __IO    uint32_t    DBIO_IE0;                                /* 0x320    Debug IO Input Enable */
        DEV_GPIO_DBIO_IE0_Field    DBIO_IE0_f;
    };
    uint32_t    RESERVED9[3];
    union
    {
        __I     uint32_t    DBIO_OUT0;                               /* 0x330    Debug IO Output Value for Read back */
        DEV_GPIO_DBIO_OUT0_Field    DBIO_OUT0_f;
    };
}DEV_GPIO_RegDef_f;
/****DEV_GPIO end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
