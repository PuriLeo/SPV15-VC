/*
 * lpm.h
 *
 *  Created on: Jun 5, 2023
 *      Author: QzThrone
 */

#ifndef PERIPH_LPM_H_
#define PERIPH_LPM_H_

#include "kss.h"

/**
 * @brief 进入低功耗睡眠模式，等待中断唤醒(WFI)
 * @return 无
 */
__STATIC_FORCEINLINE void lpm_wfi_enter()
{
    csr_clear(CSR_WFE, WFE_WFE);
    __asm volatile("wfi");
}

void lpm_set_lvd(lvd_volt_t volt, lvd_event_t event, lvd_debounce_time_t debounce, alarm_time_t period);
void lpm_set_alarm(alarm_time_t period);
void lpm_set_onoff(struct onoff_wakeup_param *param);
void lpm_standby_enter(void);
void lpm_hibernate_enter(void);

#endif /* PERIPH_LPM_H_ */
