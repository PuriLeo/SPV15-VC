#ifndef __DEV_GPIO_H__
#define __DEV_GPIO_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************GPIOn_CTL***********************************/
#define DEV_GPIO_CTL_AE2_DISABLE                                (0x0UL<<15)
#define DEV_GPIO_CTL_AE2_ENABLE                                 (0x1UL<<15)
#define DEV_GPIO_CTL_AE2_MASK                                   (0x1UL<<15)
#define DEV_GPIO_CTL_IV_DISABLE                                 (0x0UL<<14)
#define DEV_GPIO_CTL_IV_ENABLE                                  (0x1UL<<14)
#define DEV_GPIO_CTL_IV_MASK                                    (0x1UL<<14)
#define DEV_GPIO_CTL_OV_DISABLE                                 (0x0UL<<13)
#define DEV_GPIO_CTL_OV_ENABLE                                  (0x1UL<<13)
#define DEV_GPIO_CTL_OV_MASK                                    (0x1UL<<13)
#define DEV_GPIO_CTL_DS_8MA                                     (0x0UL<<12)
#define DEV_GPIO_CTL_DS_20MA                                    (0x1UL<<12)
#define DEV_GPIO_CTL_DS_MASK                                    (0x1UL<<12)
#define DEV_GPIO_CTL_LB_DISABLE                                 (0x0UL<<10)
#define DEV_GPIO_CTL_LB_ENABLE                                  (0x1UL<<10)
#define DEV_GPIO_CTL_LB_MASK                                    (0x1UL<<10)
#define DEV_GPIO_CTL_O                                          (0x1UL<<9)
#define DEV_GPIO_CTL_PD_DISABLE                                 (0x0UL<<7)
#define DEV_GPIO_CTL_PD_ENABLE                                  (0x1UL<<7)
#define DEV_GPIO_CTL_PD_MASK                                    (0x1UL<<7)
#define DEV_GPIO_CTL_PU_DISABLE                                 (0x0UL<<6)
#define DEV_GPIO_CTL_PU_ENABLE                                  (0x1UL<<6)
#define DEV_GPIO_CTL_PU_MASK                                    (0x1UL<<6)
#define DEV_GPIO_CTL_IE_DISABLE                                 (0x0UL<<5)
#define DEV_GPIO_CTL_IE_ENABLE                                  (0x1UL<<5)
#define DEV_GPIO_CTL_IE_MASK                                    (0x1UL<<5)
#define DEV_GPIO_CTL_OE_DISABLE                                 (0x0UL<<4)
#define DEV_GPIO_CTL_OE_ENABLE                                  (0x1UL<<4)
#define DEV_GPIO_CTL_OE_MASK                                    (0x1UL<<4)
#define DEV_GPIO_CTL_MFP_MASK                                   (0xfUL<<0)
/****GPIOn_CTL end****/


/***********************************GPIO_OUT0***********************************/
#define DEV_GPIO_OUT0_MASK                                      (0xffffffffUL<<0)
/****GPIO_OUT0 end****/


/***********************************GPIO_OUT1***********************************/
#define DEV_GPIO_OUT1_MASK                                      (0xfUL<<0)
/****GPIO_OUT1 end****/


/***********************************GPIO_IN0***********************************/
#define DEV_GPIO_IN0_MASK                                       (0xffffffffUL<<0)
/****GPIO_IN0 end****/


/***********************************GPIO_IN1***********************************/
#define DEV_GPIO_IN1_MASK                                       (0xfUL<<0)
/****GPIO_IN1 end****/


/***********************************GPIO_PRSTN***********************************/
#define DEV_GPIO_PRSTN_PU_DISABLE                               (0x0UL<<9)
#define DEV_GPIO_PRSTN_PU_ENABLE                                (0x1UL<<9)
#define DEV_GPIO_PRSTN_PU_MASK                                  (0x1UL<<9)
#define DEV_GPIO_PRSTN_EN_DISABLE                               (0x0UL<<8)
#define DEV_GPIO_PRSTN_EN_ENABLE                                (0x1UL<<8)
#define DEV_GPIO_PRSTN_EN_MASK                                  (0x1UL<<8)
/****GPIO_PRSTN end****/


/***********************************GPIO_PTEST***********************************/
#define DEV_GPIO_PTEST_FORCE_DISABLE                            (0x0UL<<10)
#define DEV_GPIO_PTEST_FORCE_ENABLE                             (0x1UL<<10)
#define DEV_GPIO_PTEST_FORCE_MASK                               (0x1UL<<10)
#define DEV_GPIO_PTEST_PD_DISABLE                               (0x0UL<<9)
#define DEV_GPIO_PTEST_PD_ENABLE                                (0x1UL<<9)
#define DEV_GPIO_PTEST_PD_MASK                                  (0x1UL<<9)
#define DEV_GPIO_PTEST_EN_DISABLE                               (0x0UL<<8)
#define DEV_GPIO_PTEST_EN_ENABLE                                (0x1UL<<8)
#define DEV_GPIO_PTEST_EN_MASK                                  (0x1UL<<8)
/****GPIO_PTEST end****/


/***********************************GPIO_ECLK***********************************/
#define DEV_GPIO_ECLK_EN_DISABLE                                (0x0UL<<8)
#define DEV_GPIO_ECLK_EN_ENABLE                                 (0x1UL<<8)
#define DEV_GPIO_ECLK_EN_MASK                                   (0x1UL<<8)
#define DEV_GPIO_ECLK_SEL_GPIO                                  (0x1aUL<<0)
#define DEV_GPIO_ECLK_SEL_MASK                                  (0x1fUL<<0)
/****GPIO_ECLK end****/


/***********************************GPIO_INTCn***********************************/
#define DEV_GPIO_INTCn_EVENT_NONE                               (0x0UL<<6)
#define DEV_GPIO_INTCn_EVENT_RISE                               (0x1UL<<6)
#define DEV_GPIO_INTCn_EVENT_FALL                               (0x2UL<<6)
#define DEV_GPIO_INTCn_EVENT_BOTHEDGE                           (0x3UL<<6)
#define DEV_GPIO_INTCn_EVENT_HIGH                               (0x4UL<<6)
#define DEV_GPIO_INTCn_EVENT_LOW                                (0x5UL<<6)
#define DEV_GPIO_INTCn_EVENT_MASK                               (0x7UL<<6)
#define DEV_GPIO_INTCn_SOURCE_MASK                              (0x3fUL<<0)
/****GPIO_INTCn end****/


/***********************************GPIO_INTE0***********************************/
#define DEV_GPIO_INTE0_IE_MASK                                  (0xfUL<<0)
/****GPIO_INTE0 end****/


/***********************************GPIO_PD***********************************/
#define DEV_GPIO_PD_MASK                                        (0xfUL<<0)
/****GPIO_PD end****/


/***********************************DBIO_CTL***********************************/
#define DEV_GPIO_DBIO_CTL_AIO_DBG_SEL_MASK                      (0xfffUL<<16)
#define DEV_GPIO_DBIO_CTL_AIO_DBG_EN_DISABLE                    (0x0UL<<15)
#define DEV_GPIO_DBIO_CTL_AIO_DBG_EN_ENABLE                     (0x1UL<<15)
#define DEV_GPIO_DBIO_CTL_AIO_DBG_EN_MASK                       (0x1UL<<15)
#define DEV_GPIO_DBIO_CTL_VREF_DBG_EN_DISABLE                   (0x0UL<<14)
#define DEV_GPIO_DBIO_CTL_VREF_DBG_EN_ENABLE                    (0x1UL<<14)
#define DEV_GPIO_DBIO_CTL_VREF_DBG_EN_MASK                      (0x1UL<<14)
#define DEV_GPIO_DBIO_CTL_BIT_SEL_MASK                          (0xfUL<<8)
#define DEV_GPIO_DBIO_CTL_BIT_EN                                (0x1UL<<7)
#define DEV_GPIO_DBIO_CTL_GRP_SEL_MASK                          (0x3fUL<<0)
/****DBIO_CTL end****/


/***********************************DBIO_OE0***********************************/
#define DEV_GPIO_DBIO_OE0_MASK                                  (0xffffffffUL<<0)
/****DBIO_OE0 end****/


/***********************************DBIO_IE0***********************************/
#define DEV_GPIO_DBIO_IE0_MASK                                  (0xffffffffUL<<0)
/****DBIO_IE0 end****/


/***********************************DBIO_OUT0***********************************/
#define DEV_GPIO_DBIO_OUT0_MASK                                 (0xffffffffUL<<0)
/****DBIO_OUT0 end****/


/***********************************DEV_GPIO register***********************************/
typedef struct{
    __IO    uint32_t    CTL[26];                                 /* 0x0    GPIO Control */
            uint32_t    RESERVED0[38];
    __IO    uint32_t    OUT0;                                    /* 0x100    GPIO Output0 */
    __IO    uint32_t    OUT1;                                    /* 0x104    GPIO Output1 */
            uint32_t    RESERVED1[2];
    __I     uint32_t    IN0;                                     /* 0x110    GPIO Input0 */
    __I     uint32_t    IN1;                                     /* 0x114    GPIO Input1 */
            uint32_t    RESERVED2[2];
    __IO    uint32_t    PRSTN;                                   /* 0x120    GPIO Pin Reset */
    __IO    uint32_t    PTEST;                                   /* 0x124    GPIO Pin Test */
    __IO    uint32_t    ECLK;                                    /* 0x128    GPIO External Clock */
            uint32_t    RESERVED3[53];
    __IO    uint32_t    INTCn[4];                                /* 0x200    GPIO Interrupt Control */
            uint32_t    RESERVED4[4];
    __IO    uint32_t    INTE0;                                   /* 0x220    GPIO Interrupt Enable */
            uint32_t    RESERVED5;
    __IO    uint32_t    PD;                                      /* 0x228    GPIO Pending */
            uint32_t    RESERVED6[53];
    __IO    uint32_t    DBIO_CTL;                                /* 0x300    Debug IO Control */
            uint32_t    RESERVED7[3];
    __IO    uint32_t    DBIO_OE0;                                /* 0x310    Debug IO Output Enable */
            uint32_t    RESERVED8[3];
    __IO    uint32_t    DBIO_IE0;                                /* 0x320    Debug IO Input Enable */
            uint32_t    RESERVED9[3];
    __I     uint32_t    DBIO_OUT0;                               /* 0x330    Debug IO Output Value for Read back */
}DEV_GPIO_RegDef;
/****DEV_GPIO end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
