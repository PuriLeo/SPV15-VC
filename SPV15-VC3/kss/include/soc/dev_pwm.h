#ifndef __DEV_PWM_H__
#define __DEV_PWM_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************PWMn_CTL***********************************/
#define DEV_PWM_CTL_DutyMode_NUM_MASK                           (0x3fUL<<26)
#define DEV_PWM_CTL_DutyMode_CLK_OUT                            (0x1UL<<25)
#define DEV_PWM_CTL_DutyMode_DUTY_MASK                          (0x1ffUL<<16)
#define DEV_PWM_CTL_DutyMode_LEN(total_cycle)                   (((total_cycle)-1)<<8)
#define DEV_PWM_CTL_DutyMode_LEN_MASK                           (0xffUL<<8)
#define DEV_PWM_CTL_DutyMode_PWM_IDP_LOWLEVEL                   (0x0UL<<4)
#define DEV_PWM_CTL_DutyMode_PWM_IDP_HIGHLEVEL                  (0x1UL<<4)
#define DEV_PWM_CTL_DutyMode_PWM_IDP_MASK                       (0x1UL<<4)
#define DEV_PWM_CTL_DutyMode_PWM_OE                             (0x1UL<<3)
#define DEV_PWM_CTL_DutyMode_MODE_NORMALMODE                    (0x0UL<<1)
#define DEV_PWM_CTL_DutyMode_MODE_BREATHMODE                    (0x1UL<<1)
#define DEV_PWM_CTL_DutyMode_MODE_SOFTMODE                      (0x2UL<<1)
#define DEV_PWM_CTL_DutyMode_MODE_PDMMODE                       (0x3UL<<1)
#define DEV_PWM_CTL_DutyMode_MODE_MASK                          (0x3UL<<1)
#define DEV_PWM_CTL_DutyMode_EN                                 (0x1UL<<0)
/****PWMn_CTL end****/


/***********************************PWMn_CTL***********************************/
#define DEV_PWM_CTL_BreathMode_HNUM_MASK                        (0xffUL<<24)
#define DEV_PWM_CTL_BreathMode_LNUM_MASK                        (0xffUL<<16)
#define DEV_PWM_CTL_BreathMode_QNUM_MASK                        (0xfUL<<5)
#define DEV_PWM_CTL_BreathMode_PWM_IDP_LOWLEVEL                 (0x0UL<<4)
#define DEV_PWM_CTL_BreathMode_PWM_IDP_HIGHLEVEL                (0x1UL<<4)
#define DEV_PWM_CTL_BreathMode_PWM_IDP_MASK                     (0x1UL<<4)
#define DEV_PWM_CTL_BreathMode_PWM_OE                           (0x1UL<<3)
#define DEV_PWM_CTL_BreathMode_MODE_NORMALMODE                  (0x0UL<<1)
#define DEV_PWM_CTL_BreathMode_MODE_BREATHMODE                  (0x1UL<<1)
#define DEV_PWM_CTL_BreathMode_MODE_SOFTMODE                    (0x2UL<<1)
#define DEV_PWM_CTL_BreathMode_MODE_PDMMODE                     (0x3UL<<1)
#define DEV_PWM_CTL_BreathMode_MODE_MASK                        (0x3UL<<1)
#define DEV_PWM_CTL_BreathMode_EN                               (0x1UL<<0)
/****PWMn_CTL end****/


/***********************************PWMn_CTL***********************************/
#define DEV_PWM_CTL_SoftMode_OUT_SET                            (0x1UL<<31)
#define DEV_PWM_CTL_SoftMode_OUT_VAL_MASK                       (0x3UL<<28)
#define DEV_PWM_CTL_SoftMode_MOD_OUT                            (0x1UL<<26)
#define DEV_PWM_CTL_SoftMode_CLK_OUT                            (0x1UL<<25)
#define DEV_PWM_CTL_SoftMode_SGN_FMT_SIGNEDMAGNITUDE            (0x0UL<<24)
#define DEV_PWM_CTL_SoftMode_SGN_FMT_SIGNEDCOMPLEMENT           (0x1UL<<24)
#define DEV_PWM_CTL_SoftMode_SGN_FMT_MASK                       (0x1UL<<24)
#define DEV_PWM_CTL_SoftMode_OUT_FMT_SINGLEEND                  (0x0UL<<22)
#define DEV_PWM_CTL_SoftMode_OUT_FMT_OVERTURN                   (0x1UL<<22)
#define DEV_PWM_CTL_SoftMode_OUT_FMT_DIFFERENCE                 (0x2UL<<22)
#define DEV_PWM_CTL_SoftMode_OUT_FMT_CLASS_D                    (0x3UL<<22)
#define DEV_PWM_CTL_SoftMode_OUT_FMT_MASK                       (0x3UL<<22)
#define DEV_PWM_CTL_SoftMode_FIFO_RST_FIFOWORK                  (0x0UL<<21)
#define DEV_PWM_CTL_SoftMode_FIFO_RST_FIFORESET                 (0x1UL<<21)
#define DEV_PWM_CTL_SoftMode_FIFO_RST_MASK                      (0x1UL<<21)
#define DEV_PWM_CTL_SoftMode_FIFO_THR_MASK                      (0xfUL<<16)
#define DEV_PWM_CTL_SoftMode_LEN_32_64_128_65536                (0x0UL<<15)
#define DEV_PWM_CTL_SoftMode_LEN_30_60_120_64000                (0x1UL<<15)
#define DEV_PWM_CTL_SoftMode_LEN_MASK                           (0x1UL<<15)
#define DEV_PWM_CTL_SoftMode_FIFO_CONT_STOPWHENFIFOEMPTY        (0x0UL<<14)
#define DEV_PWM_CTL_SoftMode_FIFO_CONT_CONTINUEWHENFIFOEMPTY_   (0x1UL<<14)
#define DEV_PWM_CTL_SoftMode_FIFO_CONT_MASK                     (0x1UL<<14)
#define DEV_PWM_CTL_SoftMode_FMT_1DATA                          (0x0UL<<12)
#define DEV_PWM_CTL_SoftMode_FMT_2DATA                          (0x1UL<<12)
#define DEV_PWM_CTL_SoftMode_FMT_3DATA                          (0x2UL<<12)
#define DEV_PWM_CTL_SoftMode_FMT_4DATA                          (0x3UL<<12)
#define DEV_PWM_CTL_SoftMode_FMT_MASK                           (0x3UL<<12)
#define DEV_PWM_CTL_SoftMode_RPT_MASK                           (0xfUL<<8)
#define DEV_PWM_CTL_SoftMode_WIDTH_MASK                         (0xfUL<<4)
#define DEV_PWM_CTL_SoftMode_PWM_OE                             (0x1UL<<3)
#define DEV_PWM_CTL_SoftMode_MODE_NORMALMODE                    (0x0UL<<1)
#define DEV_PWM_CTL_SoftMode_MODE_BREATHMODE                    (0x1UL<<1)
#define DEV_PWM_CTL_SoftMode_MODE_SOFTMODE                      (0x2UL<<1)
#define DEV_PWM_CTL_SoftMode_MODE_PDMMODE                       (0x3UL<<1)
#define DEV_PWM_CTL_SoftMode_MODE_MASK                          (0x3UL<<1)
#define DEV_PWM_CTL_SoftMode_EN                                 (0x1UL<<0)
/****PWMn_CTL end****/


/***********************************PWMn_CTL***********************************/
#define DEV_PWM_CTL_PDMMode_CLK_OUT                             (0x1UL<<25)
#define DEV_PWM_CTL_PDMMode_FIFO_RST_FIFOWORK                   (0x0UL<<21)
#define DEV_PWM_CTL_PDMMode_FIFO_RST_FIFORESET                  (0x1UL<<21)
#define DEV_PWM_CTL_PDMMode_FIFO_RST_MASK                       (0x1UL<<21)
#define DEV_PWM_CTL_PDMMode_FIFO_THR_MASK                       (0x1fUL<<16)
#define DEV_PWM_CTL_PDMMode_FIFO_CONT_STOPWHENFIFOEMPTY         (0x0UL<<14)
#define DEV_PWM_CTL_PDMMode_FIFO_CONT_CONTINUEWHENFIFOEMPTY     (0x1UL<<14)
#define DEV_PWM_CTL_PDMMode_FIFO_CONT_MASK                      (0x1UL<<14)
#define DEV_PWM_CTL_PDMMode_PWM_IDP_LOWLEVEL                    (0x0UL<<4)
#define DEV_PWM_CTL_PDMMode_PWM_IDP_HIGHLEVEL                   (0x1UL<<4)
#define DEV_PWM_CTL_PDMMode_PWM_IDP_MASK                        (0x1UL<<4)
#define DEV_PWM_CTL_PDMMode_PWM_OE                              (0x1UL<<3)
#define DEV_PWM_CTL_PDMMode_MODE_NORMALMODE                     (0x0UL<<1)
#define DEV_PWM_CTL_PDMMode_MODE_BREATHMODE                     (0x1UL<<1)
#define DEV_PWM_CTL_PDMMode_MODE_SOFTMODE                       (0x2UL<<1)
#define DEV_PWM_CTL_PDMMode_MODE_PDMMODE                        (0x3UL<<1)
#define DEV_PWM_CTL_PDMMode_MODE_MASK                           (0x3UL<<1)
#define DEV_PWM_CTL_PDMMode_EN                                  (0x1UL<<0)
/****PWMn_CTL end****/


/***********************************PWM0_TX_DAT***********************************/
#define DEV_PWM_PWM0_TX_DAT_DATA_MASK                           (0xffffffffUL<<0)
/****PWM0_TX_DAT end****/


/***********************************PWM0_STA***********************************/
#define DEV_PWM_PWM0_STA_WLEVEL_MASK                            (0xfUL<<2)
#define DEV_PWM_PWM0_STA_EMPTY                                  (0x1UL<<1)
#define DEV_PWM_PWM0_STA_FULL                                   (0x1UL<<0)
/****PWM0_STA end****/


/***********************************PWM_PD***********************************/
#define DEV_PWM_PD_DAT0_END                                     (0x1UL<<23)
#define DEV_PWM_PD_FIFO0_UF                                     (0x1UL<<18)
#define DEV_PWM_PD_FIFO0_OF                                     (0x1UL<<17)
#define DEV_PWM_PD_FIFO0_THR                                    (0x1UL<<16)
#define DEV_PWM_PD_BTH_END_MASK                                 (0xfUL<<8)
#define DEV_PWM_PD_PWM_END_MASK                                 (0xfUL<<0)
/****PWM_PD end****/


/***********************************PWM_IE***********************************/
#define DEV_PWM_IE_DMA0_EN                                      (0x1UL<<28)
#define DEV_PWM_IE_DAT0_END                                     (0x1UL<<23)
#define DEV_PWM_IE_FIFO0_UF                                     (0x1UL<<18)
#define DEV_PWM_IE_FIFO0_OF                                     (0x1UL<<17)
#define DEV_PWM_IE_FIFO0_THR                                    (0x1UL<<16)
#define DEV_PWM_IE_BTH_END_MASK                                 (0xfUL<<8)
#define DEV_PWM_IE_PWM_END_MASK                                 (0xfUL<<0)
/****PWM_IE end****/


/***********************************PWM_EN***********************************/
#define DEV_PWM_EN_PWM3_WE                                      (0x1UL<<19)
#define DEV_PWM_EN_PWM2_WE                                      (0x1UL<<18)
#define DEV_PWM_EN_PWM1_WE                                      (0x1UL<<17)
#define DEV_PWM_EN_PWM0_WE                                      (0x1UL<<16)
#define DEV_PWM_EN_PWM3_OE                                      (0x1UL<<7)
#define DEV_PWM_EN_PWM3_EN                                      (0x1UL<<6)
#define DEV_PWM_EN_PWM2_OE                                      (0x1UL<<5)
#define DEV_PWM_EN_PWM2_EN                                      (0x1UL<<4)
#define DEV_PWM_EN_PWM1_OE                                      (0x1UL<<3)
#define DEV_PWM_EN_PWM1_EN                                      (0x1UL<<2)
#define DEV_PWM_EN_PWM0_OE                                      (0x1UL<<1)
#define DEV_PWM_EN_PWM0_EN                                      (0x1UL<<0)
/****PWM_EN end****/


/***********************************DEV_PWM register***********************************/
typedef struct{
    __IO    uint32_t    CTL[4];                                  /* 0x0    PWM0 Control */
            uint32_t    RESERVED0[4];
    __O     uint32_t    PWM0_TX_DAT;                             /* 0x20    FIFO Write Data */
    __I     uint32_t    PWM0_STA;                                /* 0x24    FIFO Status */
            uint32_t    RESERVED1[6];
    __IO    uint32_t    PD;                                      /* 0x40    PWM Pending */
    __IO    uint32_t    IE;                                      /* 0x44    PWM Interrupt Enable */
    __IO    uint32_t    EN;                                      /* 0x48    PWM Enable */
}DEV_PWM_RegDef;
/****DEV_PWM end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
