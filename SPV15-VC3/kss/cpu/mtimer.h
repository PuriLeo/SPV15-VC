/*
 * mtime.h
 * CPU machine timer APIs
 *
 * Change Logs:
 * Date         Author      Notes
 * 2024-08-07   Qi Zhang    First version
 */

#ifndef __CPU_MTIMER_H__
#define __CPU_MTIMER_H__

#include "typedef.h"

#define	MTIMER_TICK_MS(n)		((u64)n*OSC_PMU_FREQ*2/4/KHZ - 1)

/**
* @brief      	mtimer初始化
* @details		mtimer初始化
* @param[in]	tick:需要定时的tick数
* @return		none
* @note			注意mtimer的时钟源和计数规则
*/
void mtimer_init(uint64_t tick, eclic_irq_priority_t priority);

/**
* @brief      	mtimer运行
* @details		mtimer运行
* @param[in]	none
* @return		none
* @note
*/
void mtimer_run(void);

/**
* @brief      	mtimer暂停运行
* @details		mtimer暂停运行
* @param[in]	none
* @return		none
* @note
*/
void mtimer_pause(void);

#endif /* __MTIMER_H__ */
