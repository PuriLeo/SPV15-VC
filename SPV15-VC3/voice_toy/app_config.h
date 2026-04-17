#ifndef SRC_APP_CONFIG_H_
#define SRC_APP_CONFIG_H_

#define EXT_FLASH_EN				0							//外挂资源flash使能
#define SPI_SDC_EN					0							//SDCard spi访问方式使能

#define	BREAK_POINT_PLAY_EN										//是否允许断点播放功能

/* ==================== VM功能 ==================== */
#define VM_EN						1
#define	VM_SIZE						(1 * 4096)					//必须是4K的整数倍

/* ==================== 看门狗功能 ==================== */
#define	WDOG_EN							1							//看门狗总开关

/* ==================== 程序正常工作模式下log打印控制项 ==================== */
#define	libs_debug 					1							//LOG打印总开关

#define	CONFIG_DEBUG_LIBS(X)		(X & (libs_debug))

#define	log_tag_const_i_EXCEPTION	CONFIG_DEBUG_LIBS(0)		//trap.c内log_info()打印控制
#define	log_tag_const_d_EXCEPTION	CONFIG_DEBUG_LIBS(0)		//trap.c内log_debug()打印控制
#define	log_tag_const_e_EXCEPTION	CONFIG_DEBUG_LIBS(1)		//trap.c内log_error()打印控制

#define	log_tag_const_i_NORM  		CONFIG_DEBUG_LIBS(1)
#define	log_tag_const_d_NORM   		CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_NORM   		CONFIG_DEBUG_LIBS(1)

#define	log_tag_const_i_APP  		CONFIG_DEBUG_LIBS(1)		//app.c内log_info()打印控制
#define	log_tag_const_d_APP  		CONFIG_DEBUG_LIBS(0)		//app.c内log_debug()打印控制
#define	log_tag_const_e_APP  		CONFIG_DEBUG_LIBS(1)		//app.c内log_error()打印控制


#define	log_tag_const_i_VFS  		CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_VFS  		CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_VFS  		CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_DEV  		CONFIG_DEBUG_LIBS(1)		//app.c内log_info()打印控制
#define	log_tag_const_d_DEV			CONFIG_DEBUG_LIBS(1)		//app.c内log_debug()打印控制
#define	log_tag_const_e_DEV			CONFIG_DEBUG_LIBS(1)		//app.c内log_error()打印控制

#define	log_tag_const_i_VFS_FLASH	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_VFS_FLASH	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_VFS_FLASH	CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_HEAP_1P1	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_HEAP_1P1	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_HEAP_1P1	CONFIG_DEBUG_LIBS(0)


#define	log_tag_const_i_DECODER_API	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_DECODER_API	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_DECODER_API	CONFIG_DEBUG_LIBS(0)


#define	log_tag_const_i_DSM_API		CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_DSM_API		CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_DSM_API		CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_DSM_CPU		CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_DSM_CPU		CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_DSM_CPU		CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_MP_IO  		CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_MP_IO  		CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_MP_IO 		CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_MP3_API_C  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_MP3_API_C  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_MP3_API_C 	CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_S1A_API_C  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_S1A_API_C 	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_S1A_API_C 	CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_MIDI_API_C  CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_MIDI_API_C  CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_MIDI_API_C 	CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_IMA_API_C  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_IMA_API_C  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_IMA_API_C	CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_WAV_API_C  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_WAV_API_C  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_WAV_API_C	CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_VBS_API_C  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_VBS_API_C  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_VBS_API_C	CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_SRC_API  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_SRC_API  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_SRC_API 	CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_CLT_API_C  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_CLT_API_C  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_CLT_API_C	CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_TSPS_API  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_TSPS_API  	CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_TSPS_API 	CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_TSPS  		CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_TSPS  		CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_TSPS		CONFIG_DEBUG_LIBS(0)

#define	log_tag_const_i_VM  		CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_d_VM  		CONFIG_DEBUG_LIBS(0)
#define	log_tag_const_e_VM 			CONFIG_DEBUG_LIBS(0)
/* ==================== 用于log打印的串口配置 ==================== */
#define	LOG_UARTn					0						//用于执行log输出的串口号: 		0/1
#define	LOG_UART_BAUD				1000000					//用于执行log输出的串口波特率
#define	LOG_UART_TX_PIN				GPIO_Pin_23		//用于执行log输出的串口TX引脚号    //09 for uart1 txd
















































































/* ============================= 以下为根据上述表项自动推理, 请勿修改 =============================================
    ____ ____ _________ ____ ____ ____ _________ ____ ____ ____ ____ ____ ____ _________
 * ||D |||O |||XXXXXXX|||N |||O |||T |||XXXXXXX|||M |||O |||D |||I |||F |||Y |||XXXXXXX||
 * ||__|||__|||_______|||__|||__|||__|||_______|||__|||__|||__|||__|||__|||__|||_______||
 * |/__\|/__\|/_______\|/__\|/__\|/__\|/_______\|/__\|/__\|/__\|/__\|/__\|/__\|/_______\| */

#define __LOG_UART_TX_MFP(pin, uart)	pin##_MFP_UART##uart##_TX
#define _LOG_UART_TX_MFP(pin, uart)		__LOG_UART_TX_MFP(pin, uart)
#define	LOG_UART_TX_MFP					_LOG_UART_TX_MFP(LOG_UART_TX_PIN, LOG_UARTn)

#define __LOGUARTn(x)					DEV_UART##x
#define _LOGUARTn(x)					__LOGUARTn(x)
#define	LOGUARTn						_LOGUARTn(LOG_UARTn)

#if (libs_debug == 1)
#define log_init()						kss_console_uart_init(LOG_UARTn, LOG_UART_BAUD, LOG_UART_TX_PIN, LOG_UART_TX_MFP)
#else
#define log_init()
#endif

#endif /* SRC_APP_CONFIG_H_ */
