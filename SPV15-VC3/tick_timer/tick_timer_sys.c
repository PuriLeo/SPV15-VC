#include "tick_timer_driver.h"
#include "msg.h"
#include "dsm_api.h"

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[normal]"
#include "log.h"

volatile u32 jiffies = 0;
volatile u8 isr_tick_timer_close = 0;

void tick_timer_init(void)
{
	mtimer_init(MTIMER_TICK_MS(2), IRQ_Priority_6);	//2ms
	mtimer_run();									//运行mtimer
}

void tick_timer_sleep_init(void)
{

}

u16 g_tick_cnt = 0;
void sys_tick_timer(u32 cnt)
{
	if (0 == (cnt % 5))
	{
		dsm_fade_api();
		jiffies ++;
	}
	if (0 == (cnt % 250))	//500ms
	{
		post_msg(1, MSG_500MS);
		/* cnt = 0; */
	}
}

void tick_timer_loop(void)
{
	g_tick_cnt ++;

	sys_tick_timer(g_tick_cnt);
	modules_tick_timer(g_tick_cnt);

	if (0 == (g_tick_cnt % 250))	//500ms
	{
		g_tick_cnt = 0;
	}
}

__WEAK void modules_tick_timer(u32 cnt)
{

}

/**
* @brief      	mtimer中断函数
* @details		mtimer中断函数
* @param[in]	none
* @return		none
* @note			none
*/
AS_FAST_CODE __attribute__((interrupt, aligned(4), optimize("O2"))) void mtip_irq_entry(void)
{
#if 1
	nested_irq_enter();
#endif

	tick_timer_loop();

#if 1
	nested_irq_exit();
#endif
}
