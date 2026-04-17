/*
 * onoff.c
 *
 *  Created on: Jun 20, 2023
 *      Author: QzThrone
 */

#include "onoff.h"
static void onoff_gpio_init(struct onoff_wakeup_pin *pin_cfg)
{
	const u32 pin_mode_tbl[] =
	{
		GPIO_Mode_Input_Floating,
		GPIO_Mode_Input_PU_300Kohm,
		GPIO_Mode_Input_PU_10Kohm,
		GPIO_Mode_Input_PD_100Kohm,
		GPIO_Mode_Input_PD_10Kohm
	};
	if(pin_cfg->pull_select > ONOFF_Pull_Down_10K)
	{
		return;
	}
	if(pin_cfg->pin_select > GPIO_Pin_23)
	{
		return;
	}
	gpio_init_pin(pin_cfg->pin_select,pin_mode_tbl[pin_cfg->pull_select]);
	pmu_gpio_latch_set(pin_cfg->pin_select);
}

void onoff_init(struct onoff_wakeup_param *param)
{
	if((!param->pin_count) || (!param->pins))
	{
		return;
	}

	//关闭ONOFF唤醒使能
	pmu_wak_disable(PMU_Lpm_Wakeup_Source_ONOFF0);
	pmu_wak_disable(PMU_Lpm_Wakeup_Source_ONOFF1);
	pmu_wak_disable(PMU_Lpm_Wakeup_Source_ONOFF2);
	pmu_wak_disable(PMU_Lpm_Wakeup_Source_ONOFF3);

	//关闭ONOFF中断使能
	pmu_irq_disable(PMU_IRQ_Source_ONOFF0);
	pmu_irq_disable(PMU_IRQ_Source_ONOFF1);
	pmu_irq_disable(PMU_IRQ_Source_ONOFF2);
	pmu_irq_disable(PMU_IRQ_Source_ONOFF3);

	//唤醒引脚配置
	for(u32 i=0;i<param->pin_count;i++)
	{
		onoff_gpio_init(&param->pins[i]);
	}

	//唤醒组0配置
	if(param->wakeup_group[0].bmp_pin_sel != 0)
	{
		DEV_PMU->ONOFF0_SEL = param->wakeup_group[0].bmp_pin_sel;
		DEV_PMU->ONOFF0_CTL =
				((u32)param->wakeup_group[0].mutil_pin_op << 7) |
				((u32)param->wakeup_group[0].debounce_time << 4)	|
				((u32)param->wakeup_group[0].event_edge << 2)	|
				DEV_PMU_ONOFF0_CTL_ONOFF_ON_ON	|
				DEV_PMU_ONOFF0_CTL_ONOFF_RUN_ENABLE;

		//清除ONOFF pending
		pmu_wak_clear_flag(PMU_Lpm_Wakeup_Source_ONOFF0);
		//使能ONOFF唤醒使能
		pmu_wak_enable(PMU_Lpm_Wakeup_Source_ONOFF0);
		//使能ONOFF中断
		pmu_irq_enable(PMU_IRQ_Source_ONOFF0);
	}
	else
	{
		DEV_PMU->ONOFF0_SEL = 0;
		DEV_PMU->ONOFF0_CTL = 0x40;	//default value
	}

	//唤醒组1配置
	if(param->wakeup_group[1].bmp_pin_sel != 0)
	{
		DEV_PMU->ONOFF1_SEL = param->wakeup_group[1].bmp_pin_sel;
		DEV_PMU->ONOFF1_CTL =
				((u32)param->wakeup_group[1].mutil_pin_op << 7) |
				((u32)param->wakeup_group[1].debounce_time << 4)	|
				((u32)param->wakeup_group[1].event_edge << 2)	|
				DEV_PMU_ONOFF0_CTL_ONOFF_ON_ON	|
				DEV_PMU_ONOFF0_CTL_ONOFF_RUN_ENABLE;

		//清除ONOFF pending
		pmu_wak_clear_flag(PMU_Lpm_Wakeup_Source_ONOFF1);
		//使能ONOFF唤醒使能
		pmu_wak_enable(PMU_Lpm_Wakeup_Source_ONOFF1);
		//使能ONOFF中断
		pmu_irq_enable(PMU_IRQ_Source_ONOFF1);
	}
	else
	{
		DEV_PMU->ONOFF1_SEL = 0;
		DEV_PMU->ONOFF1_CTL = 0x40;	//default value
	}

	//唤醒组2配置
	if(param->wakeup_group[2].bmp_pin_sel != 0)
	{
		DEV_PMU->ONOFF2_SEL = param->wakeup_group[2].bmp_pin_sel;
		DEV_PMU->ONOFF2_CTL =
				((u32)param->wakeup_group[2].mutil_pin_op << 7) |
				((u32)param->wakeup_group[2].debounce_time << 4)	|
				((u32)param->wakeup_group[2].event_edge << 2)	|
				DEV_PMU_ONOFF0_CTL_ONOFF_ON_ON	|
				DEV_PMU_ONOFF0_CTL_ONOFF_RUN_ENABLE;

		//清除ONOFF pending
		pmu_wak_clear_flag(PMU_Lpm_Wakeup_Source_ONOFF2);
		//使能ONOFF唤醒使能
		pmu_wak_enable(PMU_Lpm_Wakeup_Source_ONOFF2);
		//使能ONOFF中断
		pmu_irq_enable(PMU_IRQ_Source_ONOFF2);
	}
	else
	{
		DEV_PMU->ONOFF2_SEL = 0;
		DEV_PMU->ONOFF2_CTL = 0x40;	//default value
	}

	//唤醒组3配置
	if(param->wakeup_group[3].bmp_pin_sel != 0)
	{
		DEV_PMU->ONOFF3_SEL = param->wakeup_group[3].bmp_pin_sel;
		DEV_PMU->ONOFF3_CTL =
				((u32)param->wakeup_group[3].mutil_pin_op << 7) |
				((u32)param->wakeup_group[3].debounce_time << 4)	|
				((u32)param->wakeup_group[3].event_edge << 2)	|
				DEV_PMU_ONOFF0_CTL_ONOFF_ON_ON	|
				DEV_PMU_ONOFF0_CTL_ONOFF_RUN_ENABLE;

		//清除ONOFF pending
		pmu_wak_clear_flag(PMU_Lpm_Wakeup_Source_ONOFF3);
		//使能ONOFF唤醒使能
		pmu_wak_enable(PMU_Lpm_Wakeup_Source_ONOFF3);
		//使能ONOFF中断
		pmu_irq_enable(PMU_IRQ_Source_ONOFF3);
	}
	else
	{
		DEV_PMU->ONOFF3_SEL = 0;
		DEV_PMU->ONOFF3_CTL = 0x40;	//default value
	}
}

void onoff_deinit(void)
{
	DEV_PMU->ONOFF0_SEL = 0;
	DEV_PMU->ONOFF0_CTL = 0x40;	//default value
	DEV_PMU->ONOFF1_SEL = 0;
	DEV_PMU->ONOFF1_CTL = 0x40;	//default value
	DEV_PMU->ONOFF2_SEL = 0;
	DEV_PMU->ONOFF2_CTL = 0x40;	//default value
	DEV_PMU->ONOFF3_SEL = 0;
	DEV_PMU->ONOFF3_CTL = 0x40;	//default value

	//清除ONOFF pending
	pmu_wak_clear_flag(PMU_Lpm_Wakeup_Source_ONOFF0);
	pmu_wak_clear_flag(PMU_Lpm_Wakeup_Source_ONOFF1);
	pmu_wak_clear_flag(PMU_Lpm_Wakeup_Source_ONOFF2);
	pmu_wak_clear_flag(PMU_Lpm_Wakeup_Source_ONOFF3);

	//关闭ONOFF唤醒使能
	pmu_wak_disable(PMU_Lpm_Wakeup_Source_ONOFF0);
	pmu_wak_disable(PMU_Lpm_Wakeup_Source_ONOFF1);
	pmu_wak_disable(PMU_Lpm_Wakeup_Source_ONOFF2);
	pmu_wak_disable(PMU_Lpm_Wakeup_Source_ONOFF3);

	//关闭ONOFF中断使能
	pmu_irq_disable(PMU_IRQ_Source_ONOFF0);
	pmu_irq_disable(PMU_IRQ_Source_ONOFF1);
	pmu_irq_disable(PMU_IRQ_Source_ONOFF2);
	pmu_irq_disable(PMU_IRQ_Source_ONOFF3);
}
