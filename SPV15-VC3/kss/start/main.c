#include "kss.h"
#include "init.h"

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[main]"
#include "log.h"
#include "app_config.h"

extern void app(void);

void c_main(void)
{
	system_init();

	global_irq_enable();
	app();
	while(1)
	{
#if WDOG_EN
		wdt_clear();
#endif
	}
}

