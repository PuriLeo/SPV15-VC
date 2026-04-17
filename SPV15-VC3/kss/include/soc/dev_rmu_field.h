#ifndef __DEV_RMU_FIELD_H__
#define __DEV_RMU_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************RSTEN0***********************************/
typedef struct{
    __IO uint32_t DMA                 : 1;
    __IO uint32_t GPIO                : 1;
    __IO uint32_t EFUSE               : 1;
    __IO uint32_t ASU                 : 1;
    __IO uint32_t EINT                : 1;
    __IO uint32_t TIMER               : 1;
    __IO uint32_t TICK                : 1;
    __IO uint32_t SPI0                : 1;
    __IO uint32_t SPI1                : 1;
    __IO uint32_t UART0               : 1;
    __IO uint32_t UART1               : 1;
    __IO uint32_t UART2               : 1;
    __IO uint32_t I2C0                : 1;
    __IO uint32_t I2C1                : 1;
    __IO uint32_t ASI0                : 1;
    __IO uint32_t ASI1                : 1;
    __IO uint32_t IRRX                : 1;
    __IO uint32_t IRTX                : 1;
    __IO uint32_t PWM                 : 1;
    __IO uint32_t SDC                 : 1;
    __IO uint32_t USB                 : 1;
    __IO uint32_t GPADC               : 1;
    __IO uint32_t ADC                 : 1;
    __IO uint32_t DAC                 : 1;
    __IO uint32_t SRC                 : 1;
    __IO uint32_t NPU                 : 1;
    __IO uint32_t UDSP                : 1;
    __IO uint32_t AON                 : 1;
    __IO uint32_t CAMERA              : 1;
    __IO uint32_t UART3               : 1;
    __IO uint32_t MPU                 : 1;
    __IO uint32_t DSM                 : 1;
}DEV_RMU_RSTEN0_Field;
/****DEV_RMURSTEN0 end****/

/***********************************RSTEN1***********************************/
typedef struct{
    __IO uint32_t CPU                 : 1;
    __IO uint32_t SYS                 : 1;
    __IO uint32_t NORC                : 1;
    __IO uint32_t CACHE               : 1;
    __IO uint32_t RAM0                : 1;
    __IO uint32_t RAM1                : 1;
    __IO uint32_t RAM2                : 1;
    __IO uint32_t RAM3                : 1;
    __IO uint32_t RAM4                : 1;
    __IO uint32_t RAM5                : 1;
    __IO uint32_t RAM6                : 1;
    __IO uint32_t RAM7                : 1;
    __IO uint32_t DEV_BUS             : 1;
    __IO uint32_t HST_BUS             : 1;
    __IO uint32_t MEM_BUS             : 1;
    __IO uint32_t PSRAM               : 1;
         uint32_t RESERVED0           : 16;
}DEV_RMU_RSTEN1_Field;
/****DEV_RMURSTEN1 end****/

/***********************************CPUVEC***********************************/
typedef struct{
    __IO uint32_t BOOT_ADDR           : 32;
}DEV_RMU_CPUVEC_Field;
/****DEV_RMUCPUVEC end****/

/***********************************WDOG***********************************/
typedef struct{
    __IO uint32_t WDOG_EN             : 1;
    __O  uint32_t WDOG_CLR            : 1;
    __IO uint32_t IRQ_EN              : 1;
    __IO uint32_t RESET_EN            : 1;
    __IO uint32_t WDOG_TIME           : 3;
    __IO uint32_t DEFER_EN            : 1;
    __IO uint32_t DEFER_TIME          : 2;
    __I  uint32_t WDOG_PD             : 1;
         uint32_t RESERVED0           : 21;
}DEV_RMU_WDOG_Field;
/****DEV_RMUWDOG end****/

/***********************************BOOT***********************************/
typedef struct{
         uint32_t RESERVED0           : 1;
    __O  uint32_t SYS_BOOT            : 1;
    __O  uint32_t CPU_BOOT            : 1;
         uint32_t RESERVED1           : 5;
    __IO uint32_t JTAG_RST_CPU        : 1;
    __IO uint32_t JTAG_RST_DEV        : 1;
    __IO uint32_t JTAG_RST_GPIO       : 1;
    __IO uint32_t JTAG_RST_MEM        : 1;
    __IO uint32_t HLD_RST_GPIO        : 1;
         uint32_t RESERVED2           : 19;
}DEV_RMU_BOOT_Field;
/****DEV_RMUBOOT end****/

/***********************************PD***********************************/
typedef struct{
    __IO uint32_t POWER               : 1;
         uint32_t RESERVED0           : 1;
    __IO uint32_t P_RSTN              : 1;
    __IO uint32_t WDOG                : 1;
    __IO uint32_t SYS_BOOT            : 1;
    __IO uint32_t CPU_BOOT            : 1;
         uint32_t RESERVED1           : 1;
    __IO uint32_t EFUSE_INI           : 1;
         uint32_t RESERVED2           : 24;
}DEV_RMU_PD_Field;
/****DEV_RMUPD end****/

/***********************************DEV_RMU register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    RSTEN0;                                  /* 0x0    Reset Enable */
        DEV_RMU_RSTEN0_Field    RSTEN0_f;
    };
    union
    {
        __IO    uint32_t    RSTEN1;                                  /* 0x4    Reset Enable */
        DEV_RMU_RSTEN1_Field    RSTEN1_f;
    };
    uint32_t    RESERVED0[3];
    union
    {
        __IO    uint32_t    CPUVEC;                                  /* 0x14    CPU Reset Vector */
        DEV_RMU_CPUVEC_Field    CPUVEC_f;
    };
    uint32_t    RESERVED1[2];
    union
    {
        __IO    uint32_t    WDOG;                                    /* 0x20    Watch Dog Control */
        DEV_RMU_WDOG_Field    WDOG_f;
    };
    union
    {
        __IO    uint32_t    BOOT;                                    /* 0x24    Boot Control */
        DEV_RMU_BOOT_Field    BOOT_f;
    };
    uint32_t    RESERVED2[6];
    union
    {
        __IO    uint32_t    PD;                                      /* 0x40    RMU Pending */
        DEV_RMU_PD_Field    PD_f;
    };
}DEV_RMU_RegDef_f;
/****DEV_RMU end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
