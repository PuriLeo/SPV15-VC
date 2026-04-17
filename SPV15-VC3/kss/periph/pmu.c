/*
 * pmu.c
 *
 *  Created on: Jun 7, 2023
 *      Author: QzThrone
 */

#include "pmu.h"

/**
* @brief      	PMU状态初始化
* @details		PMU状态初始化
* @param[in]	none
* @return		none
* @note			休眠唤醒后，恢复PMU为默认配置
*/

void pmu_ctl_reset(void)
{
	DEV_PMU->ONOFF0_SEL = 0;
	DEV_PMU->ONOFF0_CTL = 0x40;
	DEV_PMU->ONOFF1_SEL = 0;
	DEV_PMU->ONOFF1_CTL = 0x40;
	DEV_PMU->ONOFF2_SEL = 0;
	DEV_PMU->ONOFF2_CTL = 0x40;
	DEV_PMU->ONOFF3_SEL = 0;
	DEV_PMU->ONOFF3_CTL = 0x40;
	DEV_PMU->ALARM_CTL = 0x2;
	DEV_PMU->LVD_CTL = 0x20;
	DEV_PMU->INT_EN = 0x0;
	DEV_PMU->WAK_EN = 0x0;
	DEV_PMU->GPIO_LAT = 0;
	DEV_PMU->GPIO_HLD = 0;
}


