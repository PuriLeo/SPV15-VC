/*
 * pmu.h
 *
 *  Created on: Jun 7, 2023
 *      Author: QzThrone
 */

#ifndef PERIPH_PMU_H_
#define PERIPH_PMU_H_

#include "platform.h"
#include "gpio.h"

typedef enum {
	SIOVCC_Volt_3v0 = 0ul,
	SIOVCC_Volt_2v2 = 1ul,
} pmu_siovcc_volt_t;

typedef enum {
	IOVCC_Volt_2v0 = 0ul,
	IOVCC_Volt_2v2 = 1ul,
	IOVCC_Volt_2v4 = 2ul,
	IOVCC_Volt_2v6 = 3ul,
	IOVCC_Volt_2v8 = 4ul,
	IOVCC_Volt_3v0 = 5ul,
	IOVCC_Volt_3v2 = 6ul,
	IOVCC_Volt_3v4 = 7ul
} pmu_iovcc_volt_t;

typedef enum {
	PMU_IRQ_Source_ONOFF0 = 0ul,
	PMU_IRQ_Source_ONOFF1 = 1ul,
	PMU_IRQ_Source_ONOFF2 = 2ul,
	PMU_IRQ_Source_ONOFF3 = 3ul,
	PMU_IRQ_Source_LVD = 4ul,
	PMU_IRQ_Source_LVR = 5ul,
	PMU_IRQ_Source_ALARM = 6ul,
} pmu_irq_source_t;

typedef enum {
	PMU_Lpm_Wakeup_Source_ONOFF0 = 0ul,
	PMU_Lpm_Wakeup_Source_ONOFF1 = 1ul,
	PMU_Lpm_Wakeup_Source_ONOFF2 = 2ul,
	PMU_Lpm_Wakeup_Source_ONOFF3 = 3ul,
	PMU_Lpm_Wakeup_Source_LVD = 4ul,
	PMU_Lpm_Wakeup_Source_LVR = 5ul,
	PMU_Lpm_Wakeup_Source_ALARM = 6ul,
} pmu_lpm_wakeup_source_t;

/**
 * @brief 设置IOVCC电压。
 * @param volt: 目标电压值，通过枚举定义pmu_iovcc_volt_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void pmu_iovcc_volt_set(pmu_iovcc_volt_t volt)
{
	DEV_PMU->VOLT_CTL_f.IOVCC_VOLT = volt;
}

/**
 * @brief 关闭IOVCC。
 * @return 无
 */
__STATIC_FORCEINLINE void pmu_iovcc_disable()
{
	DEV_PMU->PWR_CTL_f.NORM_IOVCC_EN = 0;
}

/**
 * @brief 设置SIOVCC电压。
 * @param volt: 目标电压值，通过枚举定义pmu_siovcc_volt_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void pmu_siovcc_volt_set(pmu_siovcc_volt_t volt)
{
	DEV_PMU->VOLT_CTL_f.SIOVCC_SEL = volt;
}

/**
 * @brief 使能指定的一个PMU中断源。
 * @param source: PMU中断源，通过枚举定义pmu_irq_source_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void pmu_irq_enable(pmu_irq_source_t source)
{
	__asm__ volatile("bseti %0, %1, %2"
					: "=r"(DEV_PMU->INT_EN)
					: "r"(DEV_PMU->INT_EN), "i"(source)
				 	);
}

/**
 * @brief 失能指定的一个PMU中断源。
 * @param source: PMU中断源，通过枚举定义pmu_irq_source_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void pmu_irq_disable(pmu_irq_source_t source)
{
	__asm__ volatile("bclri %0, %1, %2"
					: "=r"(DEV_PMU->INT_EN)
					: "r"(DEV_PMU->INT_EN), "i"(source)
				 	);
}

/**
 * @brief 查询指定PMU中断源的中断状态(Pending)。
 * @param source: PMU中断源，通过枚举定义pmu_irq_source_t选择。
 * @return 中断状态。0: 该中断源无待响应中断请求。1: 该中断源中断待响应。
 */
__STATIC_FORCEINLINE int32_t pmu_irq_get_flag(pmu_irq_source_t source)
{
	register int32_t rd;
	__asm__ volatile("bexti %0, %1, %2"
					: "=r"(rd)
					: "r"(DEV_PMU->PEND), "i"(source)
					);
	return rd;
}

/**
 * @brief 清除指定PMU中断源的中断状态(Pending)。
 * @param source: PMU中断源，通过枚举定义pmu_irq_source_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void pmu_irq_clear_flag(pmu_irq_source_t source)
{
	DEV_PMU->PEND = (1ul<<source);
}

/**
 * @brief 使能指定的一个PMU低功耗唤醒源。
 * @param source: PMU低功耗唤醒源，通过枚举定义pmu_lpm_wakeup_source_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void pmu_wak_enable(pmu_lpm_wakeup_source_t source)
{
	__asm__ volatile("bseti %0, %1, %2"
					: "=r"(DEV_PMU->WAK_EN)
					: "r"(DEV_PMU->WAK_EN), "i"(source)
				 	);
}

/**
 * @brief 失能指定的一个PMU低功耗唤醒源。
 * @param source: PMU低功耗唤醒源，通过枚举定义pmu_lpm_wakeup_source_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void pmu_wak_disable(pmu_lpm_wakeup_source_t source)
{
	__asm__ volatile("bclri %0, %1, %2"
					: "=r"(DEV_PMU->WAK_EN)
					: "r"(DEV_PMU->WAK_EN), "i"(source)
				 	);
}

/**
 * @brief 查询指定PMU低功耗唤醒源的唤醒信号状态(Pending)。
 * @param source: PMU低功耗唤醒源，通过枚举定义pmu_lpm_wakeup_source_t选择。
 * @return 唤醒信号状态。0: 无唤醒信号。1: 该唤醒源已触发唤醒信号。
 */
__STATIC_FORCEINLINE int32_t pmu_wak_get_flag(pmu_lpm_wakeup_source_t source)
{
	register int32_t rd;
	__asm__ volatile("bexti %0, %1, %2"
					: "=r"(rd)
					: "r"(DEV_PMU->PEND), "i"(source)
					);
	return rd;
}

/**
 * @brief 清除指定PMU低功耗唤醒源的唤醒信号状态(Pending)。
 * @param source: PMU低功耗唤醒源，通过枚举定义pmu_lpm_wakeup_source_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void pmu_wak_clear_flag(pmu_lpm_wakeup_source_t source)
{
	DEV_PMU->PEND = (1ul<<source);
}

/**
 * @brief 设置指定GPIO配置的休眠保持功能
 * @param pin: GPIO引脚，通过枚举定义gpio_pin_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void pmu_gpio_latch_set(gpio_pin_t pin)
{
	DEV_PMU->GPIO_LAT |= (1ul<<pin);
}

/**
 * @brief 清除指定GPIO配置的休眠保持功能
 * @param pin: GPIO引脚，通过枚举定义gpio_pin_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void pmu_gpio_latch_clear(gpio_pin_t pin)
{
	DEV_PMU->GPIO_LAT &= ~(1ul<<pin);
}

/**
 * @brief 设置指定GPIO配置的强制保持功能
 * @param pin: GPIO引脚，通过枚举定义gpio_pin_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void pmu_gpio_hold_set(gpio_pin_t pin)
{
	DEV_PMU->GPIO_HLD |= (1ul<<pin);
}

/**
 * @brief 清除指定GPIO配置的强制保持功能
 * @param pin: GPIO引脚，通过枚举定义gpio_pin_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void pmu_gpio_hold_clear(gpio_pin_t pin)
{
	DEV_PMU->GPIO_HLD &= ~(1ul<<pin);
}

void pmu_ctl_reset(void);

#endif /* PERIPH_PMU_H_ */
