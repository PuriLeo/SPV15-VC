#ifndef __DEV_DSM_H__
#define __DEV_DSM_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************DSM_CFG***********************************/
#define DEV_DSM_CFG_DSMN_DLY_MASK                               (0x3UL<<24)
#define DEV_DSM_CFG_DSMP_DLY_MASK                               (0x3UL<<20)
#define DEV_DSM_CFG_RAM_INIT                                    (0x1UL<<8)
#define DEV_DSM_CFG_NONSTOP_EN_MASK                             (0x1UL<<7)
#define DEV_DSM_CFG_SDM_TYPE_FSI_OSR_16                         (0x0UL<<5)
#define DEV_DSM_CFG_SDM_TYPE_FSI_OSR_32                         (0x1UL<<5)
#define DEV_DSM_CFG_SDM_TYPE_FSI_OSR_64                         (0x2UL<<5)
#define DEV_DSM_CFG_SDM_TYPE_FSI_OSR_128                        (0x3UL<<5)
#define DEV_DSM_CFG_SDM_TYPE_MASK                               (0x3UL<<5)
#define DEV_DSM_CFG_PWM_SEL_TRIANGLEWAVE                        (0x0UL<<4)
#define DEV_DSM_CFG_PWM_SEL_SAWTOOTHWAVE                        (0x1UL<<4)
#define DEV_DSM_CFG_PWM_SEL_MASK                                (0x1UL<<4)
#define DEV_DSM_CFG_OSR_SEL_256X                                (0x0UL<<2)
#define DEV_DSM_CFG_OSR_SEL_512X                                (0x1UL<<2)
#define DEV_DSM_CFG_OSR_SEL_1024X                               (0x2UL<<2)
#define DEV_DSM_CFG_OSR_SEL_2048X                               (0x3UL<<2)
#define DEV_DSM_CFG_OSR_SEL_MASK                                (0x3UL<<2)
#define DEV_DSM_CFG_PA_MODE_BD                                  (0x0UL<<1)
#define DEV_DSM_CFG_PA_MODE_AD                                  (0x1UL<<1)
#define DEV_DSM_CFG_PA_MODE_MASK                                (0x1UL<<1)
/****DSM_CFG end****/


/***********************************DSM_IE***********************************/
#define DEV_DSM_IE_FIFO_OVF_IE_DISABLE                          (0x0UL<<4)
#define DEV_DSM_IE_FIFO_OVF_IE_ENABLE                           (0x1UL<<4)
#define DEV_DSM_IE_FIFO_OVF_IE_MASK                             (0x1UL<<4)
#define DEV_DSM_IE_FIFO_UDF_IE_DISABLE                          (0x0UL<<3)
#define DEV_DSM_IE_FIFO_UDF_IE_ENABLE                           (0x1UL<<3)
#define DEV_DSM_IE_FIFO_UDF_IE_MASK                             (0x1UL<<3)
#define DEV_DSM_IE_FIFO_FUL_IE_DISABLE                          (0x0UL<<2)
#define DEV_DSM_IE_FIFO_FUL_IE_ENABLE                           (0x1UL<<2)
#define DEV_DSM_IE_FIFO_FUL_IE_MASK                             (0x1UL<<2)
#define DEV_DSM_IE_FIFO_EPT_IE_DISABLE                          (0x0UL<<1)
#define DEV_DSM_IE_FIFO_EPT_IE_ENABLE                           (0x1UL<<1)
#define DEV_DSM_IE_FIFO_EPT_IE_MASK                             (0x1UL<<1)
#define DEV_DSM_IE_FIFO_DMA_EN_DISABLE                          (0x0UL<<0)
#define DEV_DSM_IE_FIFO_DMA_EN_ENABLE                           (0x1UL<<0)
#define DEV_DSM_IE_FIFO_DMA_EN_MASK                             (0x1UL<<0)
/****DSM_IE end****/


/***********************************DSM_PD***********************************/
#define DEV_DSM_PD_FIFO_OVF_PD                                  (0x1UL<<4)
#define DEV_DSM_PD_FIFO_UDF_PD                                  (0x1UL<<3)
#define DEV_DSM_PD_FIFO_FUL_PD                                  (0x1UL<<2)
#define DEV_DSM_PD_FIFO_EPT_PD                                  (0x1UL<<1)
/****DSM_PD end****/


/***********************************DSM_STA***********************************/
#define DEV_DSM_STA_FIFO_FUL                                    (0x1UL<<5)
#define DEV_DSM_STA_FIFO_EPT                                    (0x1UL<<4)
#define DEV_DSM_STA_FIFO_WLVL_MASK                              (0xfUL<<0)
/****DSM_STA end****/


/***********************************DSM_WFIFO***********************************/
#define DEV_DSM_WFIFO_DSM_WFIFO_MASK                            (0xffffUL<<0)
/****DSM_WFIFO end****/


/***********************************DEV_DSM register***********************************/
typedef struct{
    __IO    uint32_t    CFG;                                     /* 0x0    DSM configuration register */
    __IO    uint32_t    IE;                                      /* 0x4    DSM interrupt enable register */
    __IO    uint32_t    PD;                                      /* 0x8    DSM pending register */
    __I     uint32_t    STA;                                     /* 0xc    DSM status register */
    __IO    uint32_t    WFIFO;                                   /* 0x10    DSM receive FIFO */
}DEV_DSM_RegDef;
/****DEV_DSM end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
