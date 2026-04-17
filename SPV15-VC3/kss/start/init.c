#include "kss.h"
#include "init.h"
#include "key.h"
#include "key_touch.h"
#include "msg.h"
#include "vfs.h"
#include "device.h"
#include "device_mge.h"
#include "tick_timer_driver.h"
#include "audio.h"
#include "dsm_api.h"
#include "vm_api.h"
#include "board.h"
#include "errno-base.h"

#include "delay.h"

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[init]"
#include "log.h"
#include "app_config.h"
#include "VC_Comm.h"

AT_DX void system_init(void)
{
	wdt_stop();

	//设置SIOVCC
	pmu_siovcc_volt_set(SIOVCC_Volt_2v2);

	//根据方案中VCC最大电压，设置IOVCC电压策略
#if LIMITED_VCC_VOLT_RANGE == 1
	pmu_iovcc_disable();
#else
	pmu_iovcc_volt_set(IOVCC_Volt_2v8);
#endif

	//设置系统时钟（Optional）
	//否则，上电默认CPU时钟为OSC_AUDIO@49.152MHz，Nor Flash时钟为CPU时钟2分频

#if 1	//样例1：使用160MHz OSC_CORE时钟作为CPU时钟，其4分频作为flash时钟
	/* 调高SYSCLK前，需要先妥善设置NORCLK分频，确保任何时刻NORCLK不会超过NOR Flash支持的最大速度 */
	clock_norclk_set(Clock_Source_Div_2);
	clock_osc_core_enable();
	clock_osc_core_set(OSC_Core_Frequency_160MHz);
	clock_sysclk_set(Sysclk_Sel_Osc_Core, Clock_Source_Div_1);
#endif

	dma_irq_init();
	/* ================================================================ */

	//调试打印初始化
	log_init();

	log_info("App starts...\r\n");

	message_init();
	tick_timer_init();
#if (KEY_IO_EN || KEY_AD_EN || KEY_MATRIX_EN || KEY_IR_EN|| KEY_TOUCH_EN)


#if KEY_TOUCH_EN
	uint32_t down_threshold[9]={250,250,250,250,250,250,250,250,250};
	uint32_t up_threshold[9]={150,150,150,150,150,150,150,150,150};

//	uint32_t down_threshold[9]={300,300,300,300,300,300,300,300,300};
//	uint32_t up_threshold[9]={200,200,200,200,200,200,200,200,200};
	touch_set_threshold( down_threshold,up_threshold);
#endif

	//key_init();
#endif

#if (WDOG_EN)
	wdt_start(WDT_2s);
#endif


	//system_init
	devices_init();
	vfs_init();
#if VM_EN > 0
	extern uint8_t __next_4k_aligned_free_block_addr;
	extern uint8_t __free_block_max_size;
	if((uint32_t)&__free_block_max_size < VM_SIZE)
	{
		log_error("No free block for VM!");
	}
	else
	{
		int err = vm_init(&g_vm_obj,INNER_FLASH_RW,&g_vm_dat,sizeof(vm_data_t),(uint32_t)&__next_4k_aligned_free_block_addr,VM_SIZE);
		log_info("vm_init():0x%08X",err);
		if(err == (-E_VM_DAT_DAMAGE_AND_EMPTY))
		{
			log_info("vm_clear()");
			vm_clear(&g_vm_obj);
		}
	}
#endif
	dsm_power_on(SR_DEFAULT);
	dsm_mode_init(31);

   //PIC user initalize
#if VC_EN
	VC_Comm_Init();
#endif

}
