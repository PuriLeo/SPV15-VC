#ifndef __DEV_DMA_FIELD_H__
#define __DEV_DMA_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************CHNn_SSA***********************************/
typedef struct{
    __IO uint32_t SRC_START_ADDR      : 32;
}DEV_DMA_CHNn_SSA_Field;
/****DEV_DMACHNn_SSA end****/

/***********************************CHNn_SOA***********************************/
typedef struct{
         uint32_t RESERVED0           : 22;
    __IO uint32_t SRC_SLOT_OFFSET     : 10;
}DEV_DMA_CHNn_SOA_Field;
/****DEV_DMACHNn_SOA end****/

/***********************************CHNn_DSA***********************************/
typedef struct{
    __IO uint32_t DST_START_ADDR      : 32;
}DEV_DMA_CHNn_DSA_Field;
/****DEV_DMACHNn_DSA end****/

/***********************************CHNn_DOA***********************************/
typedef struct{
         uint32_t RESERVED0           : 22;
    __IO uint32_t DST_SLOT_OFFSET     : 10;
}DEV_DMA_CHNn_DOA_Field;
/****DEV_DMACHNn_DOA end****/

/***********************************CHNn_LEN***********************************/
typedef struct{
    __IO uint32_t BYTE_NUM            : 16;
    __IO uint32_t SLOT_NUM            : 4;
         uint32_t RESERVED0           : 12;
}DEV_DMA_CHNn_LEN_Field;
/****DEV_DMACHNn_LEN end****/

/***********************************CHNn_CFG***********************************/
typedef struct{
    __IO uint32_t SRC_SLV             : 1;
    __IO uint32_t SRC_INC             : 1;
         uint32_t RESERVED0           : 2;
    __IO uint32_t SRC_IFS             : 3;
         uint32_t RESERVED1           : 3;
    __IO uint32_t SRC_WIDTH           : 2;
    __IO uint32_t CHN_PRIO            : 2;
         uint32_t RESERVED2           : 1;
    __IO uint32_t RELOAD              : 1;
    __IO uint32_t DST_SLV             : 1;
    __IO uint32_t DST_INC             : 1;
    __IO uint32_t LLMODE_EN           : 1;
         uint32_t RESERVED3           : 1;
    __IO uint32_t DST_IFS             : 3;
         uint32_t RESERVED4           : 5;
    __IO uint32_t PAUSE               : 1;
    __IO uint32_t CLK_ON              : 1;
         uint32_t RESERVED5           : 1;
         uint32_t RESERVED6           : 1;
}DEV_DMA_CHNn_CFG_Field;
/****DEV_DMACHNn_CFG end****/

/***********************************CHNn_STA***********************************/
typedef struct{
    __I  uint32_t RMN_BYTE_CNT        : 16;
    __I  uint32_t RMN_SLOT_CNT        : 4;
         uint32_t RESERVED0           : 12;
}DEV_DMA_CHNn_STA_Field;
/****DEV_DMACHNn_STA end****/

/***********************************CHNn_VER***********************************/
typedef struct{
    __I  uint32_t SAME_WIDTH          : 1;
    __I  uint32_t MAXBURST            : 3;
    __I  uint32_t MAXDEV              : 5;
         uint32_t RESERVED0           : 3;
    __I  uint32_t NO_WORD_GAP         : 1;
    __I  uint32_t WIDTH24             : 1;
    __I  uint32_t SLOT_OFFSET_STRIDE  : 4;
    __I  uint32_t LLMODE              : 1;
         uint32_t RESERVED1           : 13;
}DEV_DMA_CHNn_VER_Field;
/****DEV_DMACHNn_VER end****/

/***********************************EN***********************************/
typedef struct{
    __IO uint32_t CHN_EN              : 3;
         uint32_t RESERVED0           : 13;
    __O  uint32_t CHN_EN_WE           : 3;
         uint32_t RESERVED1           : 13;
}DEV_DMA_EN_Field;
/****DEV_DMAEN end****/

/***********************************IE***********************************/
typedef struct{
    __IO uint32_t TR_END_IE           : 3;
         uint32_t RESERVED0           : 5;
    __IO uint32_t HF_END_IE           : 3;
         uint32_t RESERVED1           : 5;
    __IO uint32_t SLT_END_IE          : 3;
         uint32_t RESERVED2           : 5;
    __IO uint32_t SLT_HF_IE           : 3;
         uint32_t RESERVED3           : 5;
}DEV_DMA_IE_Field;
/****DEV_DMAIE end****/

/***********************************PD***********************************/
typedef struct{
    __IO uint32_t TR_END_PD           : 3;
         uint32_t RESERVED0           : 5;
    __IO uint32_t HF_END_PD           : 3;
         uint32_t RESERVED1           : 5;
    __IO uint32_t SLT_END_PD          : 3;
         uint32_t RESERVED2           : 5;
    __IO uint32_t SLT_HF_PD           : 3;
         uint32_t RESERVED3           : 5;
}DEV_DMA_PD_Field;
/****DEV_DMAPD end****/

/***********************************VER***********************************/
typedef struct{
    __I  uint32_t MAXCHN              : 4;
         uint32_t RESERVED0           : 27;
    __I  uint32_t VLD                 : 1;
}DEV_DMA_VER_Field;
/****DEV_DMAVER end****/

/***********************************DMA_CHN register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    SSA;                                     /* 0x0    CHN 0 Source Start Address */
        DEV_DMA_CHNn_SSA_Field    SSA_f;
    };
    union
    {
        __IO    uint32_t    SOA;                                     /* 0x4    CHN 0 Source Offset Address */
        DEV_DMA_CHNn_SOA_Field    SOA_f;
    };
    union
    {
        __IO    uint32_t    DSA;                                     /* 0x8    CHN 0 Destination Start Address */
        DEV_DMA_CHNn_DSA_Field    DSA_f;
    };
    union
    {
        __IO    uint32_t    DOA;                                     /* 0xc    CHN 0 Destination Offset Address */
        DEV_DMA_CHNn_DOA_Field    DOA_f;
    };
    union
    {
        __IO    uint32_t    LEN;                                     /* 0x10    CHN 0 Transfer Block Length */
        DEV_DMA_CHNn_LEN_Field    LEN_f;
    };
    union
    {
        __IO    uint32_t    CFG;                                     /* 0x14    CHN 0 Configure */
        DEV_DMA_CHNn_CFG_Field    CFG_f;
    };
    union
    {
        __I     uint32_t    STA;                                     /* 0x18    CHN 0 Status */
        DEV_DMA_CHNn_STA_Field    STA_f;
    };
    union
    {
        __I     uint32_t    VER;                                     /* 0x1c    CHN 0 Version */
        DEV_DMA_CHNn_VER_Field    VER_f;
    };
    uint32_t    RESERVED0[56];
}DMA_CHN_RegDef_f;
/****DMA_CHN end****/

/***********************************DEV_DMA register***********************************/
typedef struct{
    union
    {
        DMA_CHN_RegDef_f    CHN[3];                                  /* 0x0    CHN 0 Source Start Address */
    };
    uint32_t    RESERVED0[832];
    union
    {
        __IO    uint32_t    EN;                                      /* 0x1000    CHN 0 Status */
        DEV_DMA_EN_Field    EN_f;
    };
    union
    {
        __IO    uint32_t    IE;                                      /* 0x1004    CHN 1 Source Start Address */
        DEV_DMA_IE_Field    IE_f;
    };
    union
    {
        __IO    uint32_t    PD;                                      /* 0x1008    CHN 1 Destination Start Address */
        DEV_DMA_PD_Field    PD_f;
    };
    union
    {
        __I     uint32_t    VER;                                     /* 0x100c    CHN 1 Transfer Block Length */
        DEV_DMA_VER_Field    VER_f;
    };
}DEV_DMA_RegDef_f;
/****DEV_DMA end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
