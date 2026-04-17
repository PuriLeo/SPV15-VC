#ifndef __DEV_MISC_H__
#define __DEV_MISC_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************CPU_CTL***********************************/
#define DEV_MISC_CPU_CTL_IRQ_MASK_DISABLE                       (0x0UL<<11)
#define DEV_MISC_CPU_CTL_IRQ_MASK_ENABLE                        (0x1UL<<11)
#define DEV_MISC_CPU_CTL_IRQ_MASK_MASK                          (0x1UL<<11)
#define DEV_MISC_CPU_CTL_NICE_EN_DISABLE                        (0x0UL<<10)
#define DEV_MISC_CPU_CTL_NICE_EN_ENABLE                         (0x1UL<<10)
#define DEV_MISC_CPU_CTL_NICE_EN_MASK                           (0x1UL<<10)
#define DEV_MISC_CPU_CTL_TX_EVT_SET0                            (0x0UL<<8)
#define DEV_MISC_CPU_CTL_TX_EVT_SET1                            (0x1UL<<8)
#define DEV_MISC_CPU_CTL_TX_EVT_TOGGLE                          (0x2UL<<8)
#define DEV_MISC_CPU_CTL_TX_EVT_MASK                            (0x3UL<<8)
#define DEV_MISC_CPU_CTL_RX_EVT_DISABLE                         (0x0UL<<7)
#define DEV_MISC_CPU_CTL_RX_EVT_ENABLE                          (0x1UL<<7)
#define DEV_MISC_CPU_CTL_RX_EVT_MASK                            (0x1UL<<7)
#define DEV_MISC_CPU_CTL_SLEEP_SEL_DEEPSLEEP                    (0x0UL<<6)
#define DEV_MISC_CPU_CTL_SLEEP_SEL_SHADOWSLEEP                  (0x1UL<<6)
#define DEV_MISC_CPU_CTL_SLEEP_SEL_MASK                         (0x1UL<<6)
#define DEV_MISC_CPU_CTL_DBG_STOP_NORMAL                        (0x0UL<<5)
#define DEV_MISC_CPU_CTL_DBG_STOP_CANNOTHALTORCONTROLTHECORE    (0x1UL<<5)
#define DEV_MISC_CPU_CTL_DBG_STOP_MASK                          (0x1UL<<5)
#define DEV_MISC_CPU_CTL_DM_MAP_EN_DISABLE                      (0x0UL<<4)
#define DEV_MISC_CPU_CTL_DM_MAP_EN_ENABLE                       (0x1UL<<4)
#define DEV_MISC_CPU_CTL_DM_MAP_EN_MASK                         (0x1UL<<4)
#define DEV_MISC_CPU_CTL_STOP_RESET_DISABLE                     (0x0UL<<3)
#define DEV_MISC_CPU_CTL_STOP_RESET_ENABLE                      (0x1UL<<3)
#define DEV_MISC_CPU_CTL_STOP_RESET_MASK                        (0x1UL<<3)
#define DEV_MISC_CPU_CTL_DM_SLEEP_DISABLE                       (0x0UL<<2)
#define DEV_MISC_CPU_CTL_DM_SLEEP_ENABLE                        (0x1UL<<2)
#define DEV_MISC_CPU_CTL_DM_SLEEP_MASK                          (0x1UL<<2)
#define DEV_MISC_CPU_CTL_JTAG2_DIS_ENABLE                       (0x0UL<<1)
#define DEV_MISC_CPU_CTL_JTAG2_DIS_DISABLE                      (0x1UL<<1)
#define DEV_MISC_CPU_CTL_JTAG2_DIS_MASK                         (0x1UL<<1)
#define DEV_MISC_CPU_CTL_JTAG_DIS_ENABLE                        (0x0UL<<0)
#define DEV_MISC_CPU_CTL_JTAG_DIS_DISABLE                       (0x1UL<<0)
#define DEV_MISC_CPU_CTL_JTAG_DIS_MASK                          (0x1UL<<0)
/****CPU_CTL end****/


/***********************************MEM_CTL***********************************/
#define DEV_MISC_MEM_CTL_MEM_LS_DISABLE                         (0x0UL<<17)
#define DEV_MISC_MEM_CTL_MEM_LS_ENABLE                          (0x1UL<<17)
#define DEV_MISC_MEM_CTL_MEM_LS_MASK                            (0x1UL<<17)
#define DEV_MISC_MEM_CTL_ROM_FAKE                               (0x1UL<<16)
#define DEV_MISC_MEM_CTL_MEM_SEL_MASK                           (0xfUL<<4)
#define DEV_MISC_MEM_CTL_CACHE_BIST_EN                          (0x1UL<<2)
#define DEV_MISC_MEM_CTL_RAMD1_BIST_EN                          (0x1UL<<1)
#define DEV_MISC_MEM_CTL_RAMD0_BIST_EN                          (0x1UL<<0)
/****MEM_CTL end****/


/***********************************MEM_STAT***********************************/
#define DEV_MISC_MEM_STAT_CACHE_BIST_FAIL                       (0x1UL<<18)
#define DEV_MISC_MEM_STAT_RAM1_BIST_FAIL                        (0x1UL<<17)
#define DEV_MISC_MEM_STAT_RAM0_BIST_FAIL                        (0x1UL<<16)
#define DEV_MISC_MEM_STAT_CACHE_BIST_DONE                       (0x1UL<<2)
#define DEV_MISC_MEM_STAT_RAM1_BIST_DONE                        (0x1UL<<1)
#define DEV_MISC_MEM_STAT_RAM0_BIST_DONE                        (0x1UL<<0)
/****MEM_STAT end****/


/***********************************PA_CTL***********************************/
#define DEV_MISC_PA_CTL_SOF_BRA                                 (0x1UL<<6)
#define DEV_MISC_PA_CTL_LVR_BRA                                 (0x1UL<<5)
#define DEV_MISC_PA_CTL_LVD_BRA                                 (0x1UL<<4)
#define DEV_MISC_PA_CTL_PA_DLSEL_MASK                           (0x3UL<<0)
/****PA_CTL end****/


/***********************************LOCK_CTL***********************************/
#define DEV_MISC_LOCK_CTL_RAM_BAN_20KB                          (0x0UL<<2)
#define DEV_MISC_LOCK_CTL_RAM_BAN_16KB                          (0x1UL<<2)
#define DEV_MISC_LOCK_CTL_RAM_BAN_MASK                          (0x1UL<<2)
#define DEV_MISC_LOCK_CTL_NICE_ACC_BAN                          (0x1UL<<1)
#define DEV_MISC_LOCK_CTL_NICE_SIMD_BAN                         (0x1UL<<0)
/****LOCK_CTL end****/


/***********************************DEV_MISC register***********************************/
typedef struct{
    __IO    uint32_t    CPU_CTL;                                 /* 0x0    CPU Control */
    __IO    uint32_t    MEM_CTL;                                 /* 0x4    Memory Control */
    __I     uint32_t    MEM_STAT;                                /* 0x8    Memory Status */
    __IO    uint32_t    PA_CTL;                                  /* 0xc    PA Control */
    __I     uint32_t    LOCK_CTL;                                /* 0x10    Lock Control */
    __I		uint32_t	RESERVED0[3];							 /* 0x14-1F	Reserved */
    __IO	uint32_t	SOFT_CTL;								 /* 0x20	Soft Control */
}DEV_MISC_RegDef;
/****DEV_MISC end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
