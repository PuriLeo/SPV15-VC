#include "kss.h"

/**
 * @brief LVD初始化
 * @param volt: LVD电压阈值，参考lvd_volt_t
 * @param event: LVD触发事件类型，参考lvd_event_t
 * @param debounce: LVD消抖时间，参考lvd_debounce_time_t
 * @return ��
 */
void lvd_init(lvd_volt_t volt, lvd_event_t event, lvd_debounce_time_t debounce)
{
	DEV_PMU->LVD_CTL = (volt<<1)|(debounce<<4)|(event<<8)|1ul;
}
