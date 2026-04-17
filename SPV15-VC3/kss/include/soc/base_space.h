#ifndef __BASE_SPACE_H__
#define __BASE_SPACE_H__
#include "dev_dma_field.h"
#include "dev_norc_field.h"
#include "dev_chip_field.h"
#include "dev_cmu_field.h"
#include "dev_rmu_field.h"
#include "dev_pmu_field.h"
#include "dev_osc_field.h"
#include "dev_global_field.h"
#include "dev_int_field.h"
#include "dev_misc_field.h"
#include "dev_spin_field.h"
#include "dev_pwm_field.h"
#include "dev_timer_field.h"
#include "dev_dsm_field.h"
#include "dev_efuse_field.h"
#include "dev_gpio_field.h"
#include "dev_uartn_field.h"
#include "dev_i2c_field.h"
#include "dev_gpadc_field.h"

#include "dev_dma.h"
#include "dev_norc.h"
#include "dev_chip.h"
#include "dev_cmu.h"
#include "dev_rmu.h"
#include "dev_pmu.h"
#include "dev_osc.h"
#include "dev_global.h"
#include "dev_int.h"
#include "dev_misc.h"
#include "dev_spin.h"
#include "dev_pwm.h"
#include "dev_timer.h"
#include "dev_dsm.h"
#include "dev_efuse.h"
#include "dev_gpio.h"
#include "dev_uartn.h"
#include "dev_i2c.h"
#include "dev_gpadc.h"

#define   DEV_DMA_BASE                       _IO_((uint32_t)0x20020000)
#define   DEV_NORC_BASE                      _IO_((uint32_t)0x20060000)
#define   DEV_CHIP_BASE                      _IO_((uint32_t)0x20000000)
#define   DEV_CMU_BASE                       _IO_((uint32_t)0x20002000)
#define   DEV_RMU_BASE                       _IO_((uint32_t)0x20003000)
#define   DEV_PMU_BASE                       _IO_((uint32_t)0x200c0000)
#define   DEV_OSC_BASE                       _IO_((uint32_t)0x20004000)
#define   DEV_GLOBAL_BASE                    _IO_((uint32_t)0x200c1000)
#define   DEV_INT_BASE                       _IO_((uint32_t)0x20005000)
#define   DEV_MISC_BASE                      _IO_((uint32_t)0x20009000)
#define   DEV_SPI0_BASE                      _IO_((uint32_t)0x20070000)
#define   DEV_SPI1_BASE                      _IO_((uint32_t)0x200d0000)
#define   DEV_PWM_BASE                       _IO_((uint32_t)0x20080000)
#define   DEV_TIMER_BASE                     _IO_((uint32_t)0x20010000)
#define   DEV_DSM_BASE                       _IO_((uint32_t)0x200b0000)
#define   DEV_EFUSE_BASE                     _IO_((uint32_t)0x200a0000)
#define   DEV_GPIO_BASE                      _IO_((uint32_t)0x20090000)
#define   DEV_UART0_BASE                     _IO_((uint32_t)0x20030000)
#define   DEV_UART1_BASE                     _IO_((uint32_t)0x20040000)
#define   DEV_I2C_BASE                       _IO_((uint32_t)0x20050000)
#define   DEV_GPADC_BASE                     _IO_((uint32_t)0x200e0000)

#define   DEV_DMA                   ((DEV_DMA_RegDef_f *) DEV_DMA_BASE)
#define   DEV_NORC                ((DEV_NORC_RegDef_f *) DEV_NORC_BASE)
#define   DEV_CHIP                ((DEV_CHIP_RegDef_f *) DEV_CHIP_BASE)
#define   DEV_CMU                   ((DEV_CMU_RegDef_f *) DEV_CMU_BASE)
#define   DEV_RMU                   ((DEV_RMU_RegDef_f *) DEV_RMU_BASE)
#define   DEV_PMU                   ((DEV_PMU_RegDef_f *) DEV_PMU_BASE)
#define   DEV_OSC                   ((DEV_OSC_RegDef_f *) DEV_OSC_BASE)
#define   DEV_GLOBAL          ((DEV_GLOBAL_RegDef_f *) DEV_GLOBAL_BASE)
#define   DEV_INT                   ((DEV_INT_RegDef_f *) DEV_INT_BASE)
#define   DEV_MISC                ((DEV_MISC_RegDef_f *) DEV_MISC_BASE)
#define   DEV_SPI0                ((DEV_SPIn_RegDef_f *) DEV_SPI0_BASE)
#define   DEV_SPI1                ((DEV_SPIn_RegDef_f *) DEV_SPI1_BASE)
#define   DEV_PWM                   ((DEV_PWM_RegDef_f *) DEV_PWM_BASE)
#define   DEV_TIMER             ((DEV_TIMER_RegDef_f *) DEV_TIMER_BASE)
#define   DEV_DSM                   ((DEV_DSM_RegDef_f *) DEV_DSM_BASE)
#define   DEV_EFUSE             ((DEV_EFUSE_RegDef_f *) DEV_EFUSE_BASE)
#define   DEV_GPIO                ((DEV_GPIO_RegDef_f *) DEV_GPIO_BASE)
#define   DEV_UART0             ((DEV_UARTn_RegDef_f *) DEV_UART0_BASE)
#define   DEV_UART1             ((DEV_UARTn_RegDef_f *) DEV_UART1_BASE)
#define   DEV_I2C                   ((DEV_I2C_RegDef_f *) DEV_I2C_BASE)
#define   DEV_GPADC             ((DEV_GPADC_RegDef_f *) DEV_GPADC_BASE)
#endif 
