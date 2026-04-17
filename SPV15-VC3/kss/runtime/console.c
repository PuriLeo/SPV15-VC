#include "kss.h"
#include "app_config.h"


#if (libs_debug == 1)

int putchar(int c)
{
	while(LOGUARTn->STA & DEV_UARTn_STA_TX_FIFO_FULL);
	LOGUARTn->TX_DAT = c;
	return c;
}

#else

int putchar(int c)
{
	return 0;
}

#endif
