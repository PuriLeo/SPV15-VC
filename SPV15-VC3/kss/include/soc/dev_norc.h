#ifndef __DEV_NORC_H__
#define __DEV_NORC_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************NORC_CTL***********************************/
#define DEV_NORC_CTL_DUAL_WIDTH                                 (0x1UL<<31)
#define DEV_NORC_CTL_DUAL_DEPTH                                 (0x1UL<<30)
#define DEV_NORC_CTL_SOFT_CONT_DISABLE                          (0x0UL<<29)
#define DEV_NORC_CTL_SOFT_CONT_ENABLE                           (0x1UL<<29)
#define DEV_NORC_CTL_SOFT_CONT_MASK                             (0x1UL<<29)
#define DEV_NORC_CTL_CACH_CONT_DISABLE                          (0x0UL<<28)
#define DEV_NORC_CTL_CACH_CONT_ENABLE                           (0x1UL<<28)
#define DEV_NORC_CTL_CACH_CONT_MASK                             (0x1UL<<28)
#define DEV_NORC_CTL_UNCA_CONT_DISABLE                          (0x0UL<<27)
#define DEV_NORC_CTL_UNCA_CONT_ENABLE                           (0x1UL<<27)
#define DEV_NORC_CTL_UNCA_CONT_MASK                             (0x1UL<<27)
#define DEV_NORC_CTL_PREF_MODE_AUTO                             (0x0UL<<26)
#define DEV_NORC_CTL_PREF_MODE_FIX                              (0x1UL<<26)
#define DEV_NORC_CTL_PREF_MODE_MASK                             (0x1UL<<26)
#define DEV_NORC_CTL_PREF_EN_DISABLE                            (0x0UL<<25)
#define DEV_NORC_CTL_PREF_EN_ENABLE                             (0x1UL<<25)
#define DEV_NORC_CTL_PREF_EN_MASK                               (0x1UL<<25)
#define DEV_NORC_CTL_NOR_WAIT_RUN                               (0x0UL<<24)
#define DEV_NORC_CTL_NOR_WAIT_WAIT                              (0x1UL<<24)
#define DEV_NORC_CTL_NOR_WAIT_MASK                              (0x1UL<<24)
#define DEV_NORC_CTL_SPI_MODE_MODE0                             (0x0UL<<22)
#define DEV_NORC_CTL_SPI_MODE_MODE1                             (0x1UL<<22)
#define DEV_NORC_CTL_SPI_MODE_MODE2                             (0x2UL<<22)
#define DEV_NORC_CTL_SPI_MODE_MODE3                             (0x3UL<<22)
#define DEV_NORC_CTL_SPI_MODE_MASK                              (0x3UL<<22)
#define DEV_NORC_CTL_STOP_CYCLE_1                               (0x0UL<<20)
#define DEV_NORC_CTL_STOP_CYCLE_2                               (0x1UL<<20)
#define DEV_NORC_CTL_STOP_CYCLE_3                               (0x2UL<<20)
#define DEV_NORC_CTL_STOP_CYCLE_4                               (0x3UL<<20)
#define DEV_NORC_CTL_STOP_CYCLE_MASK                            (0x3UL<<20)
#define DEV_NORC_CTL_HOLD_CYCLE_4                               (0x0UL<<18)
#define DEV_NORC_CTL_HOLD_CYCLE_16                              (0x1UL<<18)
#define DEV_NORC_CTL_HOLD_CYCLE_64                              (0x2UL<<18)
#define DEV_NORC_CTL_HOLD_CYCLE_256                             (0x3UL<<18)
#define DEV_NORC_CTL_HOLD_CYCLE_MASK                            (0x3UL<<18)
#define DEV_NORC_CTL_HOLD_MODE_DISABLE                          (0x0UL<<17)
#define DEV_NORC_CTL_HOLD_MODE_ENABLE                           (0x1UL<<17)
#define DEV_NORC_CTL_HOLD_MODE_MASK                             (0x1UL<<17)
#define DEV_NORC_CTL_DELAY_CHAIN_MASK                           (0x1fUL<<12)
#define DEV_NORC_CTL_DUMY_CYCLE_MASK                            (0xfUL<<8)
#define DEV_NORC_CTL_WAIT_CYCLE_MASK                            (0x3UL<<6)
#define DEV_NORC_CTL_ADR_BYTE_3BYTE                             (0x0UL<<5)
#define DEV_NORC_CTL_ADR_BYTE_4BYTE                             (0x1UL<<5)
#define DEV_NORC_CTL_ADR_BYTE_MASK                              (0x1UL<<5)
#define DEV_NORC_CTL_DIO_MODE_MOSI_AND_MISOSEPARATE             (0x0UL<<4)
#define DEV_NORC_CTL_DIO_MODE_3WIRESPI                          (0x1UL<<4)
#define DEV_NORC_CTL_DIO_MODE_MASK                              (0x1UL<<4)
#define DEV_NORC_CTL_FAST_MODE_NORMALMODE                       (0x0UL<<3)
#define DEV_NORC_CTL_FAST_MODE_FASTMODE                         (0x1UL<<3)
#define DEV_NORC_CTL_FAST_MODE_MASK                             (0x1UL<<3)
#define DEV_NORC_CTL_ADR_MODE_SINGLE                            (0x0UL<<2)
#define DEV_NORC_CTL_ADR_MODE_ACCORDINGTOSPI_WIDTH              (0x1UL<<2)
#define DEV_NORC_CTL_ADR_MODE_MASK                              (0x1UL<<2)
#define DEV_NORC_CTL_SPI_WIDTH_SINGLE                           (0x0UL<<0)
#define DEV_NORC_CTL_SPI_WIDTH_DUAL                             (0x1UL<<0)
#define DEV_NORC_CTL_SPI_WIDTH_QUAD                             (0x2UL<<0)
#define DEV_NORC_CTL_SPI_WIDTH_MASK                             (0x3UL<<0)
/****NORC_CTL end****/


/***********************************NORC_SOFT_CTL***********************************/
#define DEV_NORC_SOFT_CTL_SOFT_CMD                              (0x1UL<<12)
#define DEV_NORC_SOFT_CTL_CMD_DAT_MASK                          (0xffUL<<4)
#define DEV_NORC_SOFT_CTL_CMD_NSS_NSSIDLE                       (0x0UL<<3)
#define DEV_NORC_SOFT_CTL_CMD_NSS_NSSACTIVE                     (0x1UL<<3)
#define DEV_NORC_SOFT_CTL_CMD_NSS_MASK                          (0x1UL<<3)
#define DEV_NORC_SOFT_CTL_CMD_STA_IDLE                          (0x0UL<<2)
#define DEV_NORC_SOFT_CTL_CMD_STA_WORK                          (0x1UL<<2)
#define DEV_NORC_SOFT_CTL_CMD_STA_MASK                          (0x1UL<<2)
#define DEV_NORC_SOFT_CTL_BUFF_CLR_WORK                         (0x0UL<<1)
#define DEV_NORC_SOFT_CTL_BUFF_CLR_CLEAR                        (0x1UL<<1)
#define DEV_NORC_SOFT_CTL_BUFF_CLR_MASK                         (0x1UL<<1)
#define DEV_NORC_SOFT_CTL_SOFT_STA_STOP                         (0x0UL<<0)
#define DEV_NORC_SOFT_CTL_SOFT_STA_START                        (0x1UL<<0)
#define DEV_NORC_SOFT_CTL_SOFT_STA_MASK                         (0x1UL<<0)
/****NORC_SOFT_CTL end****/


/***********************************NORC_SOFT_STA***********************************/
#define DEV_NORC_SOFT_STA_NOR_WAIT                              (0x1UL<<6)
#define DEV_NORC_SOFT_STA_BUS_IDLE                              (0x1UL<<5)
#define DEV_NORC_SOFT_STA_EMPTY                                 (0x1UL<<4)
#define DEV_NORC_SOFT_STA_FIFO_LEVEL_MASK                       (0xfUL<<0)
/****NORC_SOFT_STA end****/


/***********************************NORC_ENCRY_CTL***********************************/
#define DEV_NORC_ENCRY_CTL_ALG_DIRECTXOR                        (0x0UL<<5)
#define DEV_NORC_ENCRY_CTL_ALG_ROUNDXOR                         (0x1UL<<5)
#define DEV_NORC_ENCRY_CTL_ALG_MASK                             (0x1UL<<5)
#define DEV_NORC_ENCRY_CTL_EN1                                  (0x1UL<<1)
#define DEV_NORC_ENCRY_CTL_EN0                                  (0x1UL<<0)
/****NORC_ENCRY_CTL end****/


/***********************************NORC_ENCRY_SEED***********************************/
#define DEV_NORC_ENCRY_SEED_MASK                                (0xffffffffUL<<0)
/****NORC_ENCRY_SEED end****/


/***********************************NORC_ENCRY_BASE0***********************************/
#define DEV_NORC_ENCRY_BASE0_ADDR_MASK                          (0x3fffUL<<12)
/****NORC_ENCRY_BASE0 end****/


/***********************************NORC_ENCRY_END0***********************************/
#define DEV_NORC_ENCRY_END0_ADDR_MASK                           (0x3fffUL<<12)
/****NORC_ENCRY_END0 end****/


/***********************************NORC_VER***********************************/
#define DEV_NORC_VER_ADR4_DISABLE                               (0x0UL<<17)
#define DEV_NORC_VER_ADR4_ENABLE                                (0x1UL<<17)
#define DEV_NORC_VER_ADR4_MASK                                  (0x1UL<<17)
#define DEV_NORC_VER_WIR8_DISABLE                               (0x0UL<<16)
#define DEV_NORC_VER_WIR8_ENABLE                                (0x1UL<<16)
#define DEV_NORC_VER_WIR8_MASK                                  (0x1UL<<16)
#define DEV_NORC_VER_WIR4_DISABLE                               (0x0UL<<15)
#define DEV_NORC_VER_WIR4_ENABLE                                (0x1UL<<15)
#define DEV_NORC_VER_WIR4_MASK                                  (0x1UL<<15)
#define DEV_NORC_VER_WIR2_DISABLE                               (0x0UL<<14)
#define DEV_NORC_VER_WIR2_ENABLE                                (0x1UL<<14)
#define DEV_NORC_VER_WIR2_MASK                                  (0x1UL<<14)
#define DEV_NORC_VER_ALG1_DISABLE                               (0x0UL<<13)
#define DEV_NORC_VER_ALG1_ENABLE                                (0x1UL<<13)
#define DEV_NORC_VER_ALG1_MASK                                  (0x1UL<<13)
#define DEV_NORC_VER_ALG0_DISABLE                               (0x0UL<<12)
#define DEV_NORC_VER_ALG0_ENABLE                                (0x1UL<<12)
#define DEV_NORC_VER_ALG0_MASK                                  (0x1UL<<12)
#define DEV_NORC_VER_SYNC_EN_SYNCHRONOUS                        (0x0UL<<11)
#define DEV_NORC_VER_SYNC_EN_ASYNCHRONOUS                       (0x1UL<<11)
#define DEV_NORC_VER_SYNC_EN_MASK                               (0x1UL<<11)
#define DEV_NORC_VER_PERF_EN_DISABLE                            (0x0UL<<10)
#define DEV_NORC_VER_PERF_EN_ENABLE                             (0x1UL<<10)
#define DEV_NORC_VER_PERF_EN_MASK                               (0x1UL<<10)
#define DEV_NORC_VER_DUAL_EN_DISABLE                            (0x0UL<<9)
#define DEV_NORC_VER_DUAL_EN_ENABLE                             (0x1UL<<9)
#define DEV_NORC_VER_DUAL_EN_MASK                               (0x1UL<<9)
#define DEV_NORC_VER_CONT_EN_DISABLE                            (0x0UL<<8)
#define DEV_NORC_VER_CONT_EN_ENABLE                             (0x1UL<<8)
#define DEV_NORC_VER_CONT_EN_MASK                               (0x1UL<<8)
#define DEV_NORC_VER_PREF_EN_DISABLE                            (0x0UL<<7)
#define DEV_NORC_VER_PREF_EN_ENABLE                             (0x1UL<<7)
#define DEV_NORC_VER_PREF_EN_MASK                               (0x1UL<<7)
#define DEV_NORC_VER_NORC_ENCR_NO                               (0x0UL<<5)
#define DEV_NORC_VER_NORC_ENCR_1AREA                            (0x1UL<<5)
#define DEV_NORC_VER_NORC_ENCR_2AREA                            (0x2UL<<5)
#define DEV_NORC_VER_NORC_ENCR_MASK                             (0x3UL<<5)
#define DEV_NORC_VER_NORC_SOFT_DISABLE                          (0x0UL<<4)
#define DEV_NORC_VER_NORC_SOFT_ENABLE                           (0x1UL<<4)
#define DEV_NORC_VER_NORC_SOFT_MASK                             (0x1UL<<4)
#define DEV_NORC_VER_NORC_SGLE_DISABLE                          (0x0UL<<3)
#define DEV_NORC_VER_NORC_SGLE_ENABLE                           (0x1UL<<3)
#define DEV_NORC_VER_NORC_SGLE_MASK                             (0x1UL<<3)
#define DEV_NORC_VER_NORC_UNCA_DISABLE                          (0x0UL<<2)
#define DEV_NORC_VER_NORC_UNCA_ENABLE                           (0x1UL<<2)
#define DEV_NORC_VER_NORC_UNCA_MASK                             (0x1UL<<2)
#define DEV_NORC_VER_NORC_BYPS_DISABLE                          (0x0UL<<1)
#define DEV_NORC_VER_NORC_BYPS_ENABLE                           (0x1UL<<1)
#define DEV_NORC_VER_NORC_BYPS_MASK                             (0x1UL<<1)
#define DEV_NORC_VER_NORC_CACH_DISABLE                          (0x0UL<<0)
#define DEV_NORC_VER_NORC_CACH_ENABLE                           (0x1UL<<0)
#define DEV_NORC_VER_NORC_CACH_MASK                             (0x1UL<<0)
/****NORC_VER end****/


/***********************************DEV_NORC register***********************************/
typedef struct{
    __IO    uint32_t    CTL;                                     /* 0x0    NORCTRL Control */
    __IO    uint32_t    SOFT_CTL;                                /* 0x4    Software Control */
    __I     uint32_t    SOFT_STA;                                /* 0x8    Software STATUS */
            uint32_t    RESERVED0[9];
    __IO    uint32_t    ENCRY_CTL;                               /* 0x30    Encrypt Control */
    __O     uint32_t    ENCRY_SEED;                              /* 0x34    Encrypt Seed */
    __IO    uint32_t    ENCRY_BASE0;                             /* 0x38    Encrypt Area0 Start Address */
    __IO    uint32_t    ENCRY_END0;                              /* 0x3c    Encrypt Area0 End Address */
            uint32_t    RESERVED1[16];
    __I     uint32_t    VER;                                     /* 0x80    Version */
}DEV_NORC_RegDef;
/****DEV_NORC end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
