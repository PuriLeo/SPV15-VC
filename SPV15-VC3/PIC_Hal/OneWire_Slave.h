/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 16:36:56
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-21 21:55:40
 */


#ifndef __ONEWIRE_SLAVE_H__
#define __ONEWIRE_SLAVE_H__



typedef struct
{
	uint8_t flag_lead_code;
	uint8_t bit_recv_index;
	uint8_t release_count;
	uint32_t bit_buffer;
	uint32_t last_code;


} onewire_ctrl_t;


typedef struct 
{	
	uint8_t   flag_write_end;
	uint8_t   index;
	uint32_t  data[256];

}onewire_slave_t ;


#define  ONEWIRE_PIN         GPIO_Pin_00    //one wire slave pin

//Wake pin mode and edge define
#define  OW_WAKE_PIN         ONEWIRE_PIN     //one wire slave wake up pin, used for sleep wake up, default to onewire pin, can be changed to other pin if needed
#define  OW_WAKE_EDGE        ONOFF_Event_Edge_Fall   //one wire slave wake up edge,
#define  OW_WAKE_PULL_MODE        ONOFF_Pull_Up_300K     //one wire slave wake up pin pull mode


#define  OW_DOUBLE_BYTES_EN    0    // 0: single byte, 1: double bytes

#if OW_DOUBLE_BYTES_EN
#define	ONEWIRE_DATA_WIDTH	(16)	//数据宽度，单位bit
#else
#define	ONEWIRE_DATA_WIDTH	(8)		//数据宽度，单位bit
#endif

/* logic level width, unit: us */
#define	LEAD_BIT_WIDTH		(5000)	//us
#define	LOGIC_0_WIDTH		(600)		//us
#define	LOGIC_1_WIDTH		(200)		//us

#define	LEAD_BIT_MIN		((uint32_t)(LEAD_BIT_WIDTH - 3000))
#define	LEAD_BIT_MAX		((uint32_t)(LEAD_BIT_WIDTH + 10000))

#define	LOGIC_0_MIN			((uint32_t)(LOGIC_0_WIDTH - 50))
#define	LOGIC_0_MAX			((uint32_t)(LOGIC_0_WIDTH + 50))
#define	LOGIC_1_MIN			((uint32_t)(LOGIC_1_WIDTH - 100))
#define	LOGIC_1_MAX			((uint32_t)(LOGIC_1_WIDTH + 100))


#define  OW_TIMER_ID           1   //定时器1， 用于判断是否超时
#define  OW_TIMER_TIMEOUT_US  5000    //定时器1超时时间，单位us，超过这个时间认为数据接收完成




void OneWire_Init(void);
void onewire_slave_deinit(void);
extern onewire_slave_t  ow_slave;

#endif
