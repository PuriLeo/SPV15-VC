#ifndef	__TICK_TIMER_DRIVER_H__
#define	__TICK_TIMER_DRIVER_H__

#include "kss.h"
#include "typedef.h"

extern volatile u32 jiffies;
void tick_timer_init(void);
void tick_timer_sleep_init(void);
void modules_tick_timer(u32 cnt);

#endif
