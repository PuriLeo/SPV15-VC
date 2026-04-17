/**
* @file  		key.h
* @brief     	TBD
* @details		TBD
* @author      	Aamu
* @date        	2023-08-10 14:23
* @version     	V0.0
* @copyright    Copyright (c) 2017-2023  SpaceTouch Inc.
*/
#ifndef SRC_KEY_H_
#define SRC_KEY_H_

#include "kss.h"

#define KEY_UART_DEBUG
#ifdef	KEY_UART_DEBUG
#define key_puts			log_info
#define key_printf			log_info
#define key_buf				log_info_hexdump
#else
#define key_puts(...)
#define key_printf(...)
#define key_buf(...)
#endif/*KEY_UART_DEBUG*/

#define	KEY_NUM			(16)	//按键数量,0~255

/*双击按键配置*/
#define KEY_DOUBLE_CLICK_EN		(0)		//双击按键使能配置
#define KEY_DOUBLE_CLICK_CNT    (35)	//双间隔时间，35*10ms

/*按键门槛值*/
#define KEY_BASE_CNT	(2)		//2*10ms
#define KEY_SHORT_CNT	(3)		//3*10ms
#define KEY_LONG_CNT	(75)	//75*10ms
#define KEY_HOLD_CNT	(15)	//15*10ms

/*按键类型定义*/
#define KEY_IO_EN				(0)	///<IO按键使能
#define KEY_AD_EN				(0)	///<AD按键使能
#define KEY_MATRIX_EN			(0)	///<矩阵按键使能
#define KEY_IR_EN				(0)	///<IR按键使能
#define KEY_TOUCH_EN			(0)	///<TOUCH按键使能

typedef struct
{
	uint32_t key_type;
    int32_t (*key_init)(void);
    void (*key_scan)(uint32_t *bitmap_buf);
} key_interface_t;

/*按键类型*/
typedef enum {
    Key_Type_IO,		///< KEY_TYPE_IO
    Key_Type_AD,		///< KEY_TYPE_AD
    Key_Type_Matrix,	///< KEY_TYPE_MATRIX
	Key_Type_IR,			///< KEY_TYPE_IR
	Key_Type_Touch		///< KEY_TYPE_TOUCH
} key_type_t;

/*按键状态*/
typedef enum
{
    Key_Status_Short	=	0,
	Key_Status_Short_Up,
	Key_Status_Long,
	Key_Status_Hold,
	Key_Status_Long_Up,
	Key_Status_Double,
	Key_Status_None		=	0xff,
} key_status_t;

/*按键值（KEY_ID）,有效的按键值应处于[0,KEY_NUM-1]*/
typedef enum
{
	//0~9
	Key_val_0 = 0,
	Key_val_1,
	Key_val_2,
	Key_val_3,
	Key_val_4,
	Key_val_5,
	Key_val_6,
	Key_val_7,
	Key_val_8,
	Key_val_9,
	//10~19
	Key_val_10 = 10,
	Key_val_11,
	Key_val_12,
	Key_val_13,
	Key_val_14,
	Key_val_15,
	Key_val_16,
	Key_val_17,
	Key_val_18,
	Key_val_19,
	//20~29
	Key_val_20 = 20,
	Key_val_21,
	Key_val_22,
	Key_val_23,
	Key_val_24,
	Key_val_25,
	Key_val_26,
	Key_val_27,
	Key_val_28,
	Key_val_29,
	//30~39
	Key_val_30 = 30,
	Key_val_31,
	Key_val_32,
	Key_val_33,
	Key_val_34,
	Key_val_35,
	Key_val_36,
	Key_val_37,
	Key_val_38,
	Key_val_39,
	//40~49
	Key_val_40 = 40,
	Key_val_41,
	Key_val_42,
	Key_val_43,
	Key_val_44,
	Key_val_45,
	Key_val_46,
	Key_val_47,
	Key_val_48,
	Key_val_49,
	//50~59
	Key_val_50 = 50,
	Key_val_51,
	Key_val_52,
	Key_val_53,
	Key_val_54,
	Key_val_55,
	Key_val_56,
	Key_val_57,
	Key_val_58,
	Key_val_59,
	//60~69
	Key_val_60 = 60,
	Key_val_61,
	Key_val_62,
	Key_val_63,
	Key_val_64,
	Key_val_65,
	Key_val_66,
	Key_val_67,
	Key_val_68,
	Key_val_69,
	//70~79
	Key_val_70 = 70,
	Key_val_71,
	Key_val_72,
	Key_val_73,
	Key_val_74,
	Key_val_75,
	Key_val_76,
	Key_val_77,
	Key_val_78,
	Key_val_79,
	//80~89
	Key_val_80 = 80,
	Key_val_81,
	Key_val_82,
	Key_val_83,
	Key_val_84,
	Key_val_85,
	Key_val_86,
	Key_val_87,
	Key_val_88,
	Key_val_89,
	//90~99
	Key_val_90 = 90,
	Key_val_91,
	Key_val_92,
	Key_val_93,
	Key_val_94,
	Key_val_95,
	Key_val_96,
	Key_val_97,
	Key_val_98,
	Key_val_99,
	//100~109
	Key_val_100 = 100,
	Key_val_101,
	Key_val_102,
	Key_val_103,
	Key_val_104,
	Key_val_105,
	Key_val_106,
	Key_val_107,
	Key_val_108,
	Key_val_109,
	//110~119
	Key_val_110 = 110,
	Key_val_111,
	Key_val_112,
	Key_val_113,
	Key_val_114,
	Key_val_115,
	Key_val_116,
	Key_val_117,
	Key_val_118,
	Key_val_119,
	//120~127
	Key_val_120 = 120,
	Key_val_121,
	Key_val_122,
	Key_val_123,
	Key_val_124,
	Key_val_125,
	Key_val_126,
	Key_val_127
	//用户自行扩充
	//...
} key_val_t;

void key_init(void);
void key_scan(void);
void key_table_sel(void *msg_filter);

#endif /* SRC_KEY_H_ */
