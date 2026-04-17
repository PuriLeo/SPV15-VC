#ifndef __DEV_CMU_H__
#define __DEV_CMU_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************CMU_CLKEN0***********************************/
#define DEV_CMU_CLKEN0_DSM                                      (0x1UL<<31)
#define DEV_CMU_CLKEN0_MPU                                      (0x1UL<<30)
#define DEV_CMU_CLKEN0_UART3                                    (0x1UL<<29)
#define DEV_CMU_CLKEN0_CAMERA                                   (0x1UL<<28)
#define DEV_CMU_CLKEN0_AON                                      (0x1UL<<27)
#define DEV_CMU_CLKEN0_USB                                      (0x1UL<<26)
#define DEV_CMU_CLKEN0_NPU                                      (0x1UL<<25)
#define DEV_CMU_CLKEN0_SRC                                      (0x1UL<<24)
#define DEV_CMU_CLKEN0_ADC2                                     (0x1UL<<23)
#define DEV_CMU_CLKEN0_ADC                                      (0x1UL<<22)
#define DEV_CMU_CLKEN0_GPADC                                    (0x1UL<<21)
#define DEV_CMU_CLKEN0_SDC1                                     (0x1UL<<20)
#define DEV_CMU_CLKEN0_SDC0                                     (0x1UL<<19)
#define DEV_CMU_CLKEN0_PWM                                      (0x1UL<<18)
#define DEV_CMU_CLKEN0_IRTX                                     (0x1UL<<17)
#define DEV_CMU_CLKEN0_IRRX                                     (0x1UL<<16)
#define DEV_CMU_CLKEN0_ASI1                                     (0x1UL<<15)
#define DEV_CMU_CLKEN0_ASI0                                     (0x1UL<<14)
#define DEV_CMU_CLKEN0_I2C1                                     (0x1UL<<13)
#define DEV_CMU_CLKEN0_I2C0                                     (0x1UL<<12)
#define DEV_CMU_CLKEN0_UART2                                    (0x1UL<<11)
#define DEV_CMU_CLKEN0_UART1                                    (0x1UL<<10)
#define DEV_CMU_CLKEN0_UART0                                    (0x1UL<<9)
#define DEV_CMU_CLKEN0_SPI1                                     (0x1UL<<8)
#define DEV_CMU_CLKEN0_SPI0                                     (0x1UL<<7)
#define DEV_CMU_CLKEN0_TICK                                     (0x1UL<<6)
#define DEV_CMU_CLKEN0_TIMER                                    (0x1UL<<5)
#define DEV_CMU_CLKEN0_EINT                                     (0x1UL<<4)
#define DEV_CMU_CLKEN0_ASU                                      (0x1UL<<3)
#define DEV_CMU_CLKEN0_EFUSE                                    (0x1UL<<2)
#define DEV_CMU_CLKEN0_GPIO                                     (0x1UL<<1)
#define DEV_CMU_CLKEN0_DMA                                      (0x1UL<<0)
/****CMU_CLKEN0 end****/


/***********************************CMU_CLKEN1***********************************/
#define DEV_CMU_CLKEN1_PSRAM                                    (0x1UL<<15)
#define DEV_CMU_CLKEN1_MEM                                      (0x1UL<<14)
#define DEV_CMU_CLKEN1_HST                                      (0x1UL<<13)
#define DEV_CMU_CLKEN1_DEV                                      (0x1UL<<12)
#define DEV_CMU_CLKEN1_MEM7                                     (0x1UL<<11)
#define DEV_CMU_CLKEN1_MEM6                                     (0x1UL<<10)
#define DEV_CMU_CLKEN1_MEM5                                     (0x1UL<<9)
#define DEV_CMU_CLKEN1_MEM4                                     (0x1UL<<8)
#define DEV_CMU_CLKEN1_MEM3                                     (0x1UL<<7)
#define DEV_CMU_CLKEN1_MEM2                                     (0x1UL<<6)
#define DEV_CMU_CLKEN1_MEM1                                     (0x1UL<<5)
#define DEV_CMU_CLKEN1_MEM0                                     (0x1UL<<4)
#define DEV_CMU_CLKEN1_CACHE                                    (0x1UL<<3)
#define DEV_CMU_CLKEN1_NOR                                      (0x1UL<<2)
#define DEV_CMU_CLKEN1_SYS                                      (0x1UL<<1)
#define DEV_CMU_CLKEN1_CPU                                      (0x1UL<<0)
/****CMU_CLKEN1 end****/


/***********************************CMU_SYSCLK***********************************/
#define DEV_CMU_SYSCLK_DIV_1                                    (0x0UL<<4)
#define DEV_CMU_SYSCLK_DIV_2                                    (0x1UL<<4)
#define DEV_CMU_SYSCLK_DIV_4                                    (0x2UL<<4)
#define DEV_CMU_SYSCLK_DIV_8                                    (0x3UL<<4)
#define DEV_CMU_SYSCLK_DIV_12                                   (0x4UL<<4)
#define DEV_CMU_SYSCLK_DIV_16                                   (0x5UL<<4)
#define DEV_CMU_SYSCLK_DIV_24                                   (0x6UL<<4)
#define DEV_CMU_SYSCLK_DIV_32                                   (0x7UL<<4)
#define DEV_CMU_SYSCLK_DIV_MASK                                 (0x7UL<<4)
#define DEV_CMU_SYSCLK_SEL_OSC_AUDIO                            (0x0UL<<0)
#define DEV_CMU_SYSCLK_SEL_OSC_CORE                             (0x1UL<<0)
#define DEV_CMU_SYSCLK_SEL_OSC_PMU                              (0x2UL<<0)
#define DEV_CMU_SYSCLK_SEL_EXT_CLK                              (0x3UL<<0)
#define DEV_CMU_SYSCLK_SEL_MASK                                 (0x3UL<<0)
/****CMU_SYSCLK end****/


/***********************************CMU_EFUSECLK***********************************/
#define DEV_CMU_EFUSECLK_SEL_OSC_DEV                            (0x0UL<<0)
#define DEV_CMU_EFUSECLK_SEL_EXT_CLK                            (0x1UL<<0)
#define DEV_CMU_EFUSECLK_SEL_MASK                               (0x1UL<<0)
/****CMU_EFUSECLK end****/


/***********************************CMU_SPInCLK***********************************/
#define DEV_CMU_SPInCLK_DIV_MASK                                (0xffUL<<4)
#define DEV_CMU_SPInCLK_SEL_OSC_AUDIO                           (0x0UL<<0)
#define DEV_CMU_SPInCLK_SEL_OSC_CORE                            (0x1UL<<0)
#define DEV_CMU_SPInCLK_SEL_SYS_CLK                             (0x2UL<<0)
#define DEV_CMU_SPInCLK_SEL_EXT_CLK                             (0x3UL<<0)
#define DEV_CMU_SPInCLK_SEL_MASK                                (0x3UL<<0)
/****CMU_SPInCLK end****/


/***********************************CMU_I2CnCLK***********************************/
#define DEV_CMU_I2CnCLK_SEL_OSC_DEV                             (0x0UL<<0)
#define DEV_CMU_I2CnCLK_SEL_EXT_CLK                             (0x1UL<<0)
#define DEV_CMU_I2CnCLK_SEL_MASK                                (0x1UL<<0)
/****CMU_I2CnCLK end****/


/***********************************CMU_UARTnCLK***********************************/
#define DEV_CMU_UARTnCLK_SEL_OSC_DEV                            (0x0UL<<0)
#define DEV_CMU_UARTnCLK_SEL_EXT_CLK                            (0x1UL<<0)
#define DEV_CMU_UARTnCLK_SEL_MASK                               (0x1UL<<0)
/****CMU_UARTnCLK end****/


/***********************************CMU_NORCLK***********************************/
#define DEV_CMU_NORCLK_DIV_1                                    (0x0UL<<4)
#define DEV_CMU_NORCLK_DIV_2                                    (0x1UL<<4)
#define DEV_CMU_NORCLK_DIV_4                                    (0x2UL<<4)
#define DEV_CMU_NORCLK_DIV_8                                    (0x3UL<<4)
#define DEV_CMU_NORCLK_DIV_12                                   (0x4UL<<4)
#define DEV_CMU_NORCLK_DIV_16                                   (0x5UL<<4)
#define DEV_CMU_NORCLK_DIV_24                                   (0x6UL<<4)
#define DEV_CMU_NORCLK_DIV_32                                   (0x7UL<<4)
#define DEV_CMU_NORCLK_DIV_MASK                                 (0x7UL<<4)
/****CMU_NORCLK end****/


/***********************************CMU_PWMnCLK***********************************/
#define DEV_CMU_PWMnCLK_RST                                     (0x1UL<<31)
#define DEV_CMU_PWMnCLK_DUTY_VAL_MASK                           (0x1fffUL<<18)
#define DEV_CMU_PWMnCLK_DUTY_MODE_DISABLE                       (0x0UL<<17)
#define DEV_CMU_PWMnCLK_DUTY_MODE_ENABLE                        (0x1UL<<17)
#define DEV_CMU_PWMnCLK_DUTY_MODE_MASK                          (0x1UL<<17)
#define DEV_CMU_PWMnCLK_DIV_MASK                                (0x1fffUL<<4)
#define DEV_CMU_PWMnCLK_SEL_OSC_PMU                             (0x0UL<<1)
#define DEV_CMU_PWMnCLK_SEL_OSC_AUDIO                           (0x1UL<<1)
#define DEV_CMU_PWMnCLK_SEL_OSC_CORE                            (0x2UL<<1)
#define DEV_CMU_PWMnCLK_SEL_EXT_CLK                             (0x3UL<<1)
#define DEV_CMU_PWMnCLK_SEL_MASK                                (0x3UL<<1)
#define DEV_CMU_PWMnCLK_EN_DISABLE                              (0x0UL<<0)
#define DEV_CMU_PWMnCLK_EN_ENABLE                               (0x1UL<<0)
#define DEV_CMU_PWMnCLK_EN_MASK                                 (0x1UL<<0)
/****CMU_PWMnCLK end****/


/***********************************CMU_TIMERnCLK***********************************/
#define DEV_CMU_TIMERnCLK_SEL_SYS_CLK                           (0x0UL<<1)
#define DEV_CMU_TIMERnCLK_SEL_OSC_PMU                           (0x1UL<<1)
#define DEV_CMU_TIMERnCLK_SEL_OSC_AUDIO                         (0x2UL<<1)
#define DEV_CMU_TIMERnCLK_SEL_OSC_CORE                          (0x3UL<<1)
#define DEV_CMU_TIMERnCLK_SEL_EXT_CLK                           (0x4UL<<1)
#define DEV_CMU_TIMERnCLK_SEL_MASK                              (0x7UL<<1)
#define DEV_CMU_TIMERnCLK_EN_DISABLE                            (0x0UL<<0)
#define DEV_CMU_TIMERnCLK_EN_ENABLE                             (0x1UL<<0)
#define DEV_CMU_TIMERnCLK_EN_MASK                               (0x1UL<<0)
/****CMU_TIMERnCLK end****/


/***********************************CMU_TICKCLK***********************************/
#define DEV_CMU_TICKCLK_DIV_4                                   (0x0UL<<4)
#define DEV_CMU_TICKCLK_DIV_16                                  (0x1UL<<4)
#define DEV_CMU_TICKCLK_DIV_MASK                                (0x1UL<<4)
#define DEV_CMU_TICKCLK_SEL_SYS_CLK                             (0x0UL<<0)
#define DEV_CMU_TICKCLK_SEL_OSC_PMU                             (0x1UL<<0)
#define DEV_CMU_TICKCLK_SEL_OSC_AUDIO                           (0x2UL<<0)
#define DEV_CMU_TICKCLK_SEL_OSC_CORE                            (0x3UL<<0)
#define DEV_CMU_TICKCLK_SEL_EXT_CLK                             (0x4UL<<0)
#define DEV_CMU_TICKCLK_SEL_MASK                                (0x7UL<<0)
/****CMU_TICKCLK end****/


/***********************************CMU_DSMCLK***********************************/
#define DEV_CMU_DSMCLK_DIV_MASK                                 (0x1fUL<<4)
#define DEV_CMU_DSMCLK_SEL_OSC_AUDIO                            (0x0UL<<0)
#define DEV_CMU_DSMCLK_SEL_EXT_CLK                              (0x1UL<<0)
#define DEV_CMU_DSMCLK_SEL_MASK                                 (0x1UL<<0)
/****CMU_DSMCLK end****/


/***********************************CMU_GPADCCLK***********************************/
#define DEV_CMU_GPADCCLK_DIV_MASK                               (0xffUL<<4)
#define DEV_CMU_GPADCCLK_SEL_OSC_AUDIO                          (0x0UL<<0)
#define DEV_CMU_GPADCCLK_SEL_EXT_CLK                            (0x1UL<<0)
#define DEV_CMU_GPADCCLK_SEL_MASK                               (0x1UL<<0)
/****CMU_GPADCCLK end****/


/***********************************CMU_DBGCTL***********************************/
#define DEV_CMU_DBGCTL_DIV_1                                    (0x0UL<<8)
#define DEV_CMU_DBGCTL_DIV_2                                    (0x1UL<<8)
#define DEV_CMU_DBGCTL_DIV_4                                    (0x2UL<<8)
#define DEV_CMU_DBGCTL_DIV_8                                    (0x3UL<<8)
#define DEV_CMU_DBGCTL_DIV_16                                   (0x4UL<<8)
#define DEV_CMU_DBGCTL_DIV_32                                   (0x5UL<<8)
#define DEV_CMU_DBGCTL_DIV_64                                   (0x6UL<<8)
#define DEV_CMU_DBGCTL_DIV_128                                  (0x7UL<<8)
#define DEV_CMU_DBGCTL_DIV_MASK                                 (0x7UL<<8)
#define DEV_CMU_DBGCTL_SEL_MASK                                 (0x7fUL<<0)
/****CMU_DBGCTL end****/


/***********************************CMU_TESTCTL***********************************/
#define DEV_CMU_TESTCTL_TEST_EN                                 (0x1UL<<8)
#define DEV_CMU_TESTCTL_EXT_CLK                                 (0x1UL<<3)
#define DEV_CMU_TESTCTL_OSC_CORE                                (0x1UL<<2)
#define DEV_CMU_TESTCTL_OSC_AUDIO                               (0x1UL<<1)
#define DEV_CMU_TESTCTL_OSC_PMU                                 (0x1UL<<0)
/****CMU_TESTCTL end****/


/***********************************DEV_CMU register***********************************/
typedef struct{
    __IO    uint32_t    CLKEN0;                                  /* 0x0    Clock Enable */
    __IO    uint32_t    CLKEN1;                                  /* 0x4    Clock Enable */
            uint32_t    RESERVED0[2];
    __IO    uint32_t    SYSCLK;                                  /* 0x10    System Clock */
            uint32_t    RESERVED1[2];
    __IO    uint32_t    EFUSECLK;                                /* 0x1c    EFUSE Clock */
    __IO    uint32_t    SPInCLK[2];                              /* 0x20    SPI0 Clock */
    __IO    uint32_t    I2CnCLK;                                 /* 0x28    I2C0 Clock */
            uint32_t    RESERVED2;
    __IO    uint32_t    UARTnCLK[2];                             /* 0x30    UART0 Clock */
            uint32_t    RESERVED3;
    __IO    uint32_t    NORCLK;                                  /* 0x3c    NOR0 Clock */
    __IO    uint32_t    PWMnCLK[4];                              /* 0x40    PWM0 Clock */
            uint32_t    RESERVED4[4];
    __IO    uint32_t    TIMERnCLK[2];                            /* 0x60    Timer0 Clock */
            uint32_t    RESERVED5[8];
    __IO    uint32_t    TICKCLK;                                 /* 0x88    TICK Clock */
            uint32_t    RESERVED6[8];
    __IO    uint32_t    DSMCLK;                                  /* 0xac    DSM Clock */
    __IO    uint32_t    GPADCCLK;                                /* 0xb0    GPADC Clock */
            uint32_t    RESERVED7[17];
    __IO    uint32_t    DBGCTL;                                  /* 0xf8    Debug Control */
    __IO    uint32_t    TESTCTL;                                 /* 0xfc    Test Control */
}DEV_CMU_RegDef;
/****DEV_CMU end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
