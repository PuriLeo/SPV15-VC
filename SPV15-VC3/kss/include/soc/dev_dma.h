#ifndef __DEV_DMA_H__
#define __DEV_DMA_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************DMA_CHNn_SSA***********************************/
#define DEV_DMA_CHNn_SSA_SRC_START_ADDR_MASK                    (0xffffffffUL<<0)
/****DMA_CHNn_SSA end****/


/***********************************DMA_CHNn_SOA***********************************/
#define DEV_DMA_CHNn_SOA_SRC_SLOT_OFFSET_MASK                   (0x3ffUL<<22)
/****DMA_CHNn_SOA end****/


/***********************************DMA_CHNn_DSA***********************************/
#define DEV_DMA_CHNn_DSA_DST_START_ADDR_MASK                    (0xffffffffUL<<0)
/****DMA_CHNn_DSA end****/


/***********************************DMA_CHNn_DOA***********************************/
#define DEV_DMA_CHNn_DOA_DST_SLOT_OFFSET_MASK                   (0x3ffUL<<22)
/****DMA_CHNn_DOA end****/


/***********************************DMA_CHNn_LEN***********************************/
#define DEV_DMA_CHNn_LEN_SLOT_NUM(_total_)                      (((_total_)-1)<<16)
#define DEV_DMA_CHNn_LEN_SLOT_NUM_MASK                          (0xfUL<<16)
#define DEV_DMA_CHNn_LEN_BYTE_NUM(_total_)                      (((_total_)-1 )<<0)
#define DEV_DMA_CHNn_LEN_BYTE_NUM_MASK                          (0xffffUL<<0)
/****DMA_CHNn_LEN end****/


/***********************************DMA_CHNn_CFG***********************************/
#define DEV_DMA_CHNn_CFG_CLK_ON_CLOCKISGATEDIFTHISCHANNELISDISABLED (0x0UL<<29)
#define DEV_DMA_CHNn_CFG_CLK_ON_CLOCKALWAYSON                   (0x1UL<<29)
#define DEV_DMA_CHNn_CFG_CLK_ON_MASK                            (0x1UL<<29)
#define DEV_DMA_CHNn_CFG_PAUSE_WORK                             (0x0UL<<28)
#define DEV_DMA_CHNn_CFG_PAUSE_PAUSE                            (0x1UL<<28)
#define DEV_DMA_CHNn_CFG_PAUSE_MASK                             (0x1UL<<28)
#define DEV_DMA_CHNn_CFG_DST_IFS_MASK                           (0x7UL<<20)
#define DEV_DMA_CHNn_CFG_LLMODE_EN                              (0x1UL<<18)
#define DEV_DMA_CHNn_CFG_DST_INC_FIX                            (0x0UL<<17)
#define DEV_DMA_CHNn_CFG_DST_INC_INCREMENT                      (0x1UL<<17)
#define DEV_DMA_CHNn_CFG_DST_INC_MASK                           (0x1UL<<17)
#define DEV_DMA_CHNn_CFG_DST_SLV_MEMORY                         (0x0UL<<16)
#define DEV_DMA_CHNn_CFG_DST_SLV_DEVICE                         (0x1UL<<16)
#define DEV_DMA_CHNn_CFG_DST_SLV_MASK                           (0x1UL<<16)
#define DEV_DMA_CHNn_CFG_RELOAD_DISABLE                         (0x0UL<<15)
#define DEV_DMA_CHNn_CFG_RELOAD_ENABLE                          (0x1UL<<15)
#define DEV_DMA_CHNn_CFG_RELOAD_MASK                            (0x1UL<<15)
#define DEV_DMA_CHNn_CFG_CHN_PRIO_MASK                          (0x3UL<<12)
#define DEV_DMA_CHNn_CFG_SRC_WIDTH_08BIT                        (0x0UL<<10)
#define DEV_DMA_CHNn_CFG_SRC_WIDTH_16BIT                        (0x1UL<<10)
#define DEV_DMA_CHNn_CFG_SRC_WIDTH_32BIT                        (0x3UL<<10)
#define DEV_DMA_CHNn_CFG_SRC_WIDTH_MASK                         (0x3UL<<10)
#define DEV_DMA_CHNn_CFG_SRC_IFS_MASK                           (0x7UL<<4)
#define DEV_DMA_CHNn_CFG_SRC_INC_FIX                            (0x0UL<<1)
#define DEV_DMA_CHNn_CFG_SRC_INC_INCREMENT                      (0x1UL<<1)
#define DEV_DMA_CHNn_CFG_SRC_INC_MASK                           (0x1UL<<1)
#define DEV_DMA_CHNn_CFG_SRC_SLV_MEMORY                         (0x0UL<<0)
#define DEV_DMA_CHNn_CFG_SRC_SLV_DEVICE                         (0x1UL<<0)
#define DEV_DMA_CHNn_CFG_SRC_SLV_MASK                           (0x1UL<<0)
/****DMA_CHNn_CFG end****/


/***********************************DMA_CHNn_STA***********************************/
#define DEV_DMA_CHNn_STA_RMN_SLOT_CNT_MASK                      (0xfUL<<16)
#define DEV_DMA_CHNn_STA_RMN_BYTE_CNT_MASK                      (0xffffUL<<0)
/****DMA_CHNn_STA end****/


/***********************************DMA_CHNn_VER***********************************/
#define DEV_DMA_CHNn_VER_LLMODE                                 (0x1UL<<18)
#define DEV_DMA_CHNn_VER_SLOT_OFFSET_STRIDE_MASK                (0xfUL<<14)
#define DEV_DMA_CHNn_VER_WIDTH24                                (0x1UL<<13)
#define DEV_DMA_CHNn_VER_NO_WORD_GAP                            (0x1UL<<12)
#define DEV_DMA_CHNn_VER_MAXDEV_MASK                            (0x1fUL<<4)
#define DEV_DMA_CHNn_VER_MAXBURST_MASK                          (0x7UL<<1)
#define DEV_DMA_CHNn_VER_SAME_WIDTH                             (0x1UL<<0)
/****DMA_CHNn_VER end****/


/***********************************DMA_EN***********************************/
#define DEV_DMA_EN_CHN_EN_WE_MASK                               (0x7UL<<16)
#define DEV_DMA_EN_CHN_EN_MASK                                  (0x7UL<<0)
/****DMA_EN end****/


/***********************************DMA_IE***********************************/
#define DEV_DMA_IE_SLT_HF_IE_MASK                               (0x7UL<<24)
#define DEV_DMA_IE_SLT_END_IE_MASK                              (0x7UL<<16)
#define DEV_DMA_IE_HF_END_IE_MASK                               (0x7UL<<8)
#define DEV_DMA_IE_TR_END_IE_MASK                               (0x7UL<<0)
/****DMA_IE end****/


/***********************************DMA_PD***********************************/
#define DEV_DMA_PD_SLT_HF_PD_MASK                               (0x7UL<<24)
#define DEV_DMA_PD_SLT_END_PD_MASK                              (0x7UL<<16)
#define DEV_DMA_PD_HF_END_PD_MASK                               (0x7UL<<8)
#define DEV_DMA_PD_TR_END_PD_MASK                               (0x7UL<<0)
/****DMA_PD end****/


/***********************************DMA_VER***********************************/
#define DEV_DMA_VER_VLD                                         (0x1UL<<31)
#define DEV_DMA_VER_MAXCHN_MASK                                 (0xfUL<<0)
/****DMA_VER end****/


/***********************************DMA_CHN register***********************************/
typedef struct{
    __IO    uint32_t    SSA;                                     /* 0x0    CHN 0 Source Start Address */
    __IO    uint32_t    SOA;                                     /* 0x4    CHN 0 Source Offset Address */
    __IO    uint32_t    DSA;                                     /* 0x8    CHN 0 Destination Start Address */
    __IO    uint32_t    DOA;                                     /* 0xc    CHN 0 Destination Offset Address */
    __IO    uint32_t    LEN;                                     /* 0x10    CHN 0 Transfer Block Length */
    __IO    uint32_t    CFG;                                     /* 0x14    CHN 0 Configure */
    __I     uint32_t    STA;                                     /* 0x18    CHN 0 Status */
    __I     uint32_t    VER;                                     /* 0x1c    CHN 0 Version */
            uint32_t    RESERVED0[56];
}DMA_CHN_RegDef;
/****DMA_CHN end****/

/***********************************DEV_DMA register***********************************/
typedef struct{
            DMA_CHN_RegDef    CHN[3];                                  /* 0x0    CHN 0 Source Start Address */
            uint32_t    RESERVED0[832];
    __IO    uint32_t    EN;                                      /* 0x1000    CHN 0 Status */
    __IO    uint32_t    IE;                                      /* 0x1004    CHN 1 Source Start Address */
    __IO    uint32_t    PD;                                      /* 0x1008    CHN 1 Destination Start Address */
    __I     uint32_t    VER;                                     /* 0x100c    CHN 1 Transfer Block Length */
}DEV_DMA_RegDef;
/****DEV_DMA end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
