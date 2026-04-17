#include "kss.h"
#include "msg.h"
#include "circular_buf.h"
#include <stdarg.h>
#include "app_config.h"

#if 1
#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[msg]"
#include "log.h"

#define MSG_ENTER_CRITICAL()	cpu_enter_critical()
#define MSG_EXIT_CRITICAL()		cpu_exit_critical()

#define EVENT_TOTAL     (1+(sizeof(event2msg)/2 -1)/32)

static const u16 event2msg[] =
{

	MSG_MP3_FILE_END,
	MSG_MP3_FILE_ERR,
	MSG_MP3_LOOP,

	MSG_S1A_FILE_END,
	MSG_S1A_FILE_ERR,
	MSG_S1A_LOOP,

	MSG_MIDI_FILE_END,
	MSG_MIDI_FILE_ERR,
	MSG_MIDI_LOOP,

	MSG_IMA_FILE_END,
	MSG_IMA_FILE_ERR,
	MSG_IMA_LOOP,

	MSG_WAV_FILE_END,
	MSG_WAV_FILE_ERR,
	MSG_WAV_LOOP,

	MSG_WFILE_FULL,


	MSG_OTG_IN,  /* 20 */
	MSG_OTG_OUT,
	MSG_USB_DISK_IN,
	MSG_USB_DISK_OUT,
	MSG_PC_IN,
	MSG_PC_OUT,  /* 25 */
	MSG_PC_SPK,  /* 26 */
	MSG_PC_MIC,  /* 27 */
	MSG_SDMMCA_IN,
	MSG_SDMMCA_OUT,
	MSG_AUX_IN,
	MSG_AUX_OUT,
	MSG_EXTFLSH_IN,

	NO_MSG,
};

static cbuffer_t msg_cbuf;
static u32 event_buf[EVENT_TOTAL] = {0};
static u32 msg_pool[MAX_POOL];

static void event_init(void)
{
	cpu_enter_critical();
	for (u32 i = 0; i < EVENT_TOTAL; i++)
	{
		event_buf[i] = 0;
	}
	cpu_exit_critical();
}

static void clear_one_event(u32 event)
{
	if (event >= ARRAY_SIZE(event2msg))
	{
		return;
	}
	cpu_enter_critical();
	event_buf[event / 32] &= ~BIT(event % 32);
	cpu_exit_critical();
}

static u32 get_event(void)
{
	cpu_enter_critical();
	u32 event_cls;
	for (u32 i = 0; i < EVENT_TOTAL; i++)
	{
		event_cls = __riscv_clz_32(event_buf[i]);
		if (event_cls != 32)
		{
			cpu_exit_critical();
			/* log_info(" has event 0x%x\n",i*32 + (31 - event_cls)); */
			return i * 32 + (31 - event_cls);
		}
	}
	cpu_exit_critical();

	return NO_EVENT;
}

static u32 event2msg_api(u32 event)
{
	return event2msg[event];
}

bool get_event_status(u32 event)
{
	cpu_enter_critical();
	if (event_buf[event / 32] & BIT(event % 32))
	{
		cpu_exit_critical();
		return TRUE;
	}
	cpu_exit_critical();
	return FALSE;
}

int get_msg(int len, int *msg)
{
	u32 param = 0;
	u16 *t_msg = (u16 *)&param;
	//get_msg
	/* OS_ENTER_CRITICAL(); */
	MSG_ENTER_CRITICAL();
	u32 event = get_event();

	if (event != NO_EVENT)
	{
		/* log_info("event 0x%x\n", event); */
		clear_one_event(event);
		msg[0] = event2msg[event];
		//log_info("event_mag %d\n ", msg[0]);
		/* OS_EXIT_CRITICAL(); */
		MSG_EXIT_CRITICAL();
		return MSG_NO_ERROR;
	}

	u32 tlen = cbuf_read(&msg_cbuf, (void *)t_msg, MSG_HEADER_BYTE_LEN);

	if (MSG_HEADER_BYTE_LEN != tlen)
	{
		/* if (MSG_HEADER_BYTE_LEN != cbuf_read(&msg_cbuf, (void *)&param, MSG_HEADER_BYTE_LEN)) { */
		/* memset(msg, NO_MSG, len); */
		/* OS_EXIT_CRITICAL(); */
		MSG_EXIT_CRITICAL();

		/* log_info(" gm a 0x%x\n",param); */
		/*get no msg,cpu enter idle.why do this? TODO*/
		__WFI();
		msg[0] = NO_MSG;
		return MSG_NO_MSG;
	}
	/* log_info(" gm a 0x%x\n",param); */
	msg[0] = t_msg[0] & (MSG_HEADER_ALL_BIT >> MSG_PARAM_BIT_LEN);
	u32 param_len = param >> MSG_TYPE_BIT_LEN;
	if (param_len > (len - 1))
	{
		/* OS_EXIT_CRITICAL(); */
		MSG_EXIT_CRITICAL();
		return MSG_BUF_NOT_ENOUGH;
	}

	u32 rlen = cbuf_read(&msg_cbuf, (void *)(msg + 1), param_len * sizeof(int));
	if ((param_len * sizeof(int)) != rlen)
	{
		/* OS_EXIT_CRITICAL(); */
		MSG_EXIT_CRITICAL();
		return MSG_CBUF_ERROR;
	}

	/* OS_EXIT_CRITICAL(); */
	MSG_EXIT_CRITICAL();
	return MSG_NO_ERROR;
}

int post_event(int event)
{
	if (event >= ARRAY_SIZE(event2msg))
	{
		return MSG_EVENT_PARAM_ERROR;
	}
	/* log_info("evenr post : 0x%x\n", event); */
	cpu_enter_critical();
	event_buf[event / 32] |= BIT(event % 32);
	cpu_exit_critical();
	return MSG_NO_ERROR;
}

int post_msg(int argc, ...)
{
	u32 param;
	u16 *t_msg = (u16 *)&param;
	va_list argptr;
	cpu_enter_critical();
	va_start(argptr, argc);
	if (!cbuf_is_write_able(&msg_cbuf, (argc - 1)*sizeof(int) + MSG_HEADER_BYTE_LEN))
	{
		cpu_exit_critical();
		return MSG_BUF_NOT_ENOUGH;
	}

	t_msg[0] = (MSG_HEADER_ALL_BIT >> MSG_PARAM_BIT_LEN) & va_arg(argptr, int);
	t_msg[0] = ((argc - 1) << (MSG_TYPE_BIT_LEN)) | t_msg[0];

	/* log_info(" msg 0x%x\n", t_msg[0]); */
	cbuf_write(&msg_cbuf, (void *)&t_msg[0], MSG_HEADER_BYTE_LEN);

	for (u32 i = 0; i < argc - 1; i++)
	{
		param = va_arg(argptr, int);
		cbuf_write(&msg_cbuf, (void *)&param, sizeof(int));
	}
	va_end(argptr);
	cpu_exit_critical();
	return MSG_NO_ERROR;
}

void clear_all_message(void)
{
	cbuf_clear(&msg_cbuf);
}

void message_init(void)
{
	event_init();
	cbuf_init(&msg_cbuf, msg_pool, sizeof(msg_pool));
	cbuf_clear(&msg_cbuf);
}
#endif
