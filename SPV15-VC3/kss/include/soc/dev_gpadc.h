#ifndef __DEV_GPADC_H__
#define __DEV_GPADC_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************GPADC_CTL***********************************/
#define DEV_GPADC_CTL_DBG_EN_DISABLE                            (0x0UL<<31)
#define DEV_GPADC_CTL_DBG_EN_ENABLE                             (0x1UL<<31)
#define DEV_GPADC_CTL_DBG_EN_MASK                               (0x1UL<<31)
#define DEV_GPADC_CTL_GPADC_SH_TSEL_46_24_576MHZ                (0x0UL<<30)
#define DEV_GPADC_CTL_GPADC_SH_TSEL_558_24_576MHZ               (0x1UL<<30)
#define DEV_GPADC_CTL_GPADC_SH_TSEL_MASK                        (0x1UL<<30)
#define DEV_GPADC_CTL_TOUCH_CYCLE_MASK                          (0xfUL<<24)
#define DEV_GPADC_CTL_DRQ_EN_DISABLE                            (0x0UL<<23)
#define DEV_GPADC_CTL_DRQ_EN_ENABLE                             (0x1UL<<23)
#define DEV_GPADC_CTL_DRQ_EN_MASK                               (0x1UL<<23)
#define DEV_GPADC_CTL_TIMER_SEL_TIMER0                          (0x0UL<<21)
#define DEV_GPADC_CTL_TIMER_SEL_TIMER1                          (0x1UL<<21)
#define DEV_GPADC_CTL_TIMER_SEL_MASK                            (0x1UL<<21)
#define DEV_GPADC_CTL_TIMER_EN_DISABLE                          (0x0UL<<20)
#define DEV_GPADC_CTL_TIMER_EN_ENABLE                           (0x1UL<<20)
#define DEV_GPADC_CTL_TIMER_EN_MASK                             (0x1UL<<20)
#define DEV_GPADC_CTL_TOUCH_EN_DISABLE                          (0x0UL<<2)
#define DEV_GPADC_CTL_TOUCH_EN_ENABLE                           (0x1UL<<2)
#define DEV_GPADC_CTL_TOUCH_EN_MASK                             (0x1UL<<2)
#define DEV_GPADC_CTL_GPADC_EN_DISABLE                          (0x0UL<<1)
#define DEV_GPADC_CTL_GPADC_EN_ENABLE                           (0x1UL<<1)
#define DEV_GPADC_CTL_GPADC_EN_MASK                             (0x1UL<<1)
#define DEV_GPADC_CTL_SAMPLE_RUN                                (0x1UL<<0)
/****GPADC_CTL end****/


/***********************************GPADC_SEL***********************************/
#define DEV_GPADC_SEL_TOUCH_CHN_SEL_MASK                        (0x1ffUL<<16)
#define DEV_GPADC_SEL_GPADC_CHN_SEL_MASK                        (0xfffUL<<0)
/****GPADC_SEL end****/


/***********************************GPADC_IE***********************************/
#define DEV_GPADC_IE_TOUCH_IE                                   (0x1UL<<3)
#define DEV_GPADC_IE_TOUT_IE                                    (0x1UL<<2)
#define DEV_GPADC_IE_MAX_IE                                     (0x1UL<<1)
#define DEV_GPADC_IE_DAT_END_IE                                 (0x1UL<<0)
/****GPADC_IE end****/


/***********************************GPADC_PD***********************************/
#define DEV_GPADC_PD_TOUCH_PD                                   (0x1UL<<3)
#define DEV_GPADC_PD_TOUT_PD                                    (0x1UL<<2)
#define DEV_GPADC_PD_MAX_PD                                     (0x1UL<<1)
#define DEV_GPADC_PD_DAT_END_PD                                 (0x1UL<<0)
/****GPADC_PD end****/


/***********************************GPADC_DAT***********************************/
#define DEV_GPADC_DAT_GPADC_DAT_MASK                            (0xffffUL<<0)
/****GPADC_DAT end****/


/***********************************DEV_GPADC register***********************************/
typedef struct{
    __IO    uint32_t    CTL;                                     /* 0x0    GPADC control register */
    __IO    uint32_t    SEL;                                     /* 0x4    GPADC channel select */
    __IO    uint32_t    IE;                                      /* 0x8    GPADC interrupt enable */
    __IO    uint32_t    PD;                                      /* 0xc    GPADC pending */
    __I     uint32_t    DAT;                                     /* 0x10    GPADC channel result data */
}DEV_GPADC_RegDef;
/****DEV_GPADC end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
