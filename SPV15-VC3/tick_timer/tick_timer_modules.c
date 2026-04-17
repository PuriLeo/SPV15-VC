#include "tick_timer_driver.h"
#include "msg.h"

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[normal]"
#include "log.h"

void modules_tick_timer(u32 cnt)
{
	if (0 == (cnt % 5))
	{
#if KEY_IR_EN
		ir_timeout();
#endif
		post_msg(1, MSG_10MS);
	}

	if (0 == (cnt % 10))
	{
		post_msg(1, MSG_20MS);

	}
	if (0 == (cnt % 50))	//200ms
	{
		post_msg(1, MSG_100MS);
	}

	if (0 == (cnt % 100))	//200ms
	{
	}

	if (0 == (cnt % 125))	//250ms
	{
	}


}
