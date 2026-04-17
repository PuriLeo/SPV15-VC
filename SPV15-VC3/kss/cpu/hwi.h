/*
 * hwi.h
 * HW Interrupt APIs
 *
 * Change Logs:
 * Date         Author      Notes
 * 2024-08-07   Qi Zhang    First version
 */

#ifndef CPU_HWI_H_
#define CPU_HWI_H_

#include "platform.h"

/**
 * @brief 注册一个中断。
 * @param source: 需要注册的中断源，通过枚举定义IRQn_Type选择。
 * @param irq_entry:中断服务函数。
 * @param priority: 该中断的抢占优先级，通过枚举定义eclic_irq_priority_t选择。
 * @return 无
 */
void hwi_install(IRQn_Type source, void (*irq_entry)(void), eclic_irq_priority_t priority);

/**
 * @brief 注销一个中断。
 * @param source: 需要注销的中断源，通过枚举定义IRQn_Type选择。
 * @return 无
 */
void hwi_uninstall(IRQn_Type source);

/**
 * @brief 触发SWI中断。
 * @param 无。
 * @return 无
 * @note 使用SWI中断功能前，也
 *
 * 需要调用hwi_install()进行注册
 */
__STATIC_FORCEINLINE void swi_set_pending() {
	DEV_MISC->SOFT_CTL_f.SOFT_SET = 1;
}

__STATIC_FORCEINLINE void swi_clear_pending() {
	DEV_MISC->SOFT_CTL_f.SOFT_PD = 1;
}

__STATIC_FORCEINLINE int32_t swi_get_pending() {
	return DEV_MISC->SOFT_CTL_f.SOFT_PD;
}

#endif /* CPU_HWI_H_ */
