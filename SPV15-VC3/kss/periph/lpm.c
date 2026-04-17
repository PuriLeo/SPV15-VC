/*
 * lpm.c
 *
 *  Created on: Jun 6, 2023
 *      Author: QzThrone
 */

#include "lpm.h"
#include "flash_api.h"

void lpm_set_alarm(alarm_time_t period)
{
	pmu_wak_clear_flag(PMU_Lpm_Wakeup_Source_ALARM);
	alarm_init(Alarm_As_Low_Power_Mode_Wakeup_Source, period);
	pmu_wak_enable(PMU_Lpm_Wakeup_Source_ALARM);
	pmu_irq_enable(PMU_IRQ_Source_ALARM);
}

void lpm_set_lvd(lvd_volt_t volt, lvd_event_t event, lvd_debounce_time_t debounce, alarm_time_t period)
{
	pmu_wak_clear_flag(PMU_Lpm_Wakeup_Source_LVD);
	lvd_init(volt, event, debounce);
	alarm_init(Alarm_As_Low_Power_Mode_Wakeup_Source, period);
	DEV_PMU->ALARM_CTL_f.DET_TIME = 3;	//8ms
	DEV_PMU->ALARM_CTL_f.ALARM_DET = 1;
	pmu_wak_enable(PMU_Lpm_Wakeup_Source_LVD);
	pmu_irq_enable(PMU_IRQ_Source_LVD);
}

void lpm_set_onoff(struct onoff_wakeup_param *param)
{
	onoff_init(param);
}

__WEAK void lpm_standby_wakeup_handler(uint32_t pmu_pend)
{
	switch(_rv32_ctz(pmu_pend)) {
	  case PMU_Lpm_Wakeup_Source_ONOFF0:
		  break;
	  case PMU_Lpm_Wakeup_Source_ONOFF1:
		  break;
	  case PMU_Lpm_Wakeup_Source_ONOFF2:
		  break;
	  case PMU_Lpm_Wakeup_Source_ONOFF3:
		  break;
	  case PMU_Lpm_Wakeup_Source_LVD:
		  break;
	  case PMU_Lpm_Wakeup_Source_LVR:
		  break;
	  case PMU_Lpm_Wakeup_Source_ALARM:
	  		  break;
	  default:
		  break;
	}
}

void lpm_standby_enter()
{
    uint32_t meip_bak = 0ul;
    uint32_t is_msip_enabled;
    uint32_t is_mtip_enabled;

    cpu_enter_critical();

    /*==================================================*/
    is_msip_enabled = ECLIC_GetEnableIRQ(IRQ_Source_MSIP);
    if(is_msip_enabled) {
    	ECLIC_DisableIRQ(IRQ_Source_MSIP);
    }
	SysTimer->MSIP &= ~SysTimer_MSIP_MSIP_Msk;

    is_mtip_enabled = ECLIC_GetEnableIRQ(IRQ_Source_MTIP);
    if(is_mtip_enabled) {
    	ECLIC_DisableIRQ(IRQ_Source_MTIP);
    }
    ECLIC_ClearPendingIRQ (IRQ_Source_MTIP);

    for(uint32_t i=0; i<14; i++) {
    	meip_bak |= (ECLIC_GetEnableIRQ(i+19)<<i);
    	ECLIC_DisableIRQ(i+19);
    }
    /*==================================================*/
	__set_wfi_sleepmode(WFI_DEEP_SLEEP);

    ECLIC_EnableIRQ(IRQ_Source_PMU);

    DEV_PMU->STATE_CTL =  DEV_PMU_STATE_CTL_STATE_MODE_POSTPONE
    					 |DEV_PMU_STATE_CTL_STATE_SET_STANDBY;
	lpm_wfi_enter();

    lpm_standby_wakeup_handler(DEV_PMU->PEND);

    DEV_PMU->PEND = 0xFF;

    ECLIC_DisableIRQ(IRQ_Source_PMU);

	__set_wfi_sleepmode(WFI_SHALLOW_SLEEP);
    /*==================================================*/
    if(is_msip_enabled) {
    	ECLIC_EnableIRQ(IRQ_Source_MSIP);
    }

    if(is_mtip_enabled) {
    	ECLIC_EnableIRQ(IRQ_Source_MTIP);
    }

    uint32_t is_irq_enabled;
    for(uint32_t i=0; i<14; i++) {
    	is_irq_enabled = _rv32_bext(meip_bak, i);
    	if(is_irq_enabled) {
        	ECLIC_EnableIRQ(i+19);
    	}
    }
    /*==================================================*/

    cpu_exit_critical();
}

void lpm_hibernate_enter(void)
{
    global_irq_disable();
#if SYSFLASH_USE_NORVCC
    do
    {
    	DEV_PMU->PEND = DEV_PMU->WAK_EN;
		DEV_PMU->STATE_CTL =  DEV_PMU_STATE_CTL_STATE_MODE_IMMEDIATELY
							 |DEV_PMU_STATE_CTL_STATE_SET_HIBERNATE;

		for(uint32_t i=0;i<8;i++)
		{
			DEV_PMU->PEND = DEV_PMU_PEND_RCL_PEND_MASK;
			while(!DEV_PMU->PEND_f.RCL_PEND);
		}
    }while(1);
#else
    flash_op_init(Spi_Ch0,Spi_Baud_24M);
    flash_op_power_down();
#endif
}

