/*
 * soc.c
 *
 *  Created on: Jul 21, 2023
 *      Author: QzThrone
 */


#include "kss.h"

void soc_reboot(void)
{
	clock_osc_audio_enable();
	clock_sysclk_set(Sysclk_Sel_Osc_Audio, Clock_Source_Div_2);
	DEV_RMU->BOOT_f.SYS_BOOT = 1;
	while(1) {};
}


