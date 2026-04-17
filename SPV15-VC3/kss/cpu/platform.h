/* ----------------------------------------------------------------------
 * Project:      SPV Software Stack (kss)
 * Title:        platform.h
 * -------------------------------------------------------------------- */
/*
 * Copyright (C) 2025 SpaceTouch Inc. All rights reserved.
 *
 */

#ifndef __PLATFORM_H__
#define __PLATFORM_H__

#include <stddef.h>
#include "typedef.h"
#include "riscv_encoding.h"

/****************************************************************************
 * 						Clock Frequency Definitions							*
 ****************************************************************************/

#define	KHZ				(1000)
#define	MHZ				(1000000)
#define OSC_PMU_FREQ	((u32)(32 * KHZ))

/****************************************************************************
 * 							IRQ Definitions									*
 ****************************************************************************/

#include "base_space.h"

#define IREGION_BASE			(0x18000000UL)
#define __ECLIC_PRESENT			1                    				/* ECLIC is present */
#define __ECLIC_BASEADDR		(IREGION_BASE + 0x20000)
#define __SYSTIMER_PRESENT		1									/* SYSTIMER is present */
#define __SYSTIMER_BASEADDR		(IREGION_BASE + 0x30000)

typedef enum
{
	IRQ_Source_MSIP         = 3,    /* 3:  Machine software interrupt */
	IRQ_Source_MTIP         = 7,    /* 7:  Machine timer interrupt */
	IRQ_Source_UART1        = 19,   /* 19: UART1 interrupt */
	IRQ_Source_SPI1         = 20,   /* 20: SPI1 interrupt */
	IRQ_Source_I2C0         = 21,   /* 21: I2C interrupt */
	IRQ_Source_PMU          = 22,   /* 22: PMU interrupt */
	IRQ_Source_DMA          = 23,   /* 23: DMA interrupt */
	IRQ_Source_GPIO         = 24,   /* 24: GPIO input interrupt */
	IRQ_Source_UART0        = 25,   /* 25: UART0 interrupt */
	IRQ_Source_TIMER        = 26,   /* 26: Timer interrupt */
	IRQ_Source_SPI0         = 27,   /* 27: SPI0 interrupt */
	IRQ_Source_PWM          = 28,   /* 28: PWM interrupt */
	IRQ_Source_DSM          = 29,   /* 29: DSM interrupt */
	IRQ_Source_WDT          = 30,   /* 30: Watch Dog Timer interrupt */
	IRQ_Source_GPADC		= 31,   /* 31: ADC interrupt */
	IRQ_Source_SWI          = 32,   /* 31: SOFT interrupt */
} IRQn_Type;

typedef enum
{
	IRQ_Priority_0			= 0,	/* Lowest pre-emption priority */
	IRQ_Priority_1 			= 1,
	IRQ_Priority_2 			= 2,
	IRQ_Priority_3 			= 3,
	IRQ_Priority_4 			= 4,
	IRQ_Priority_5 			= 5,
	IRQ_Priority_6 			= 6,
	IRQ_Priority_7			= 7
} eclic_irq_priority_t;

#define  NUM_OF_IRQ	33
typedef struct {
	__IO u32 Entry[NUM_OF_IRQ];
} eclic_irq_vector_t;

extern u32 vector_base[sizeof(eclic_irq_vector_t)>>2];
#define	  VTABLE_BASE	((u32)(_IO_(0x40000000)))
#define   Vtable    	((eclic_irq_vector_t *) VTABLE_BASE)

/****************************************************************************
 * 						System Runtime Parameters							*
 ****************************************************************************/
typedef struct {
	__IO u32 Osc_Core_Frequency;
	__IO u32 Sysclk_Frequency;
	__IO u32 Osc_Audio_Frequency;
	__I  u32 PROHIBITED_SLOT3;
	__IO u32 ASR_Frame_Energy_LnE;
	__IO u32 DECODER_SEQ;
	__IO u32 Extclk_Frequency;
	__I  u32 PROHIBITED_SLOT7;
	__IO u32 RESERVED8;
	__IO u32 RESERVED9;
	__IO u32 RESERVED10;
} soc_runtime_t;

#define	SoC_Runtime	  ((soc_runtime_t *) VTABLE_BASE)

/****************************************************************************/

#define	__BITMANIP_PRESENT	1
#define __INC_INTRINSIC_API	1
#define	__DSP_PRESENT 0
#include "nmsis_core.h"

/****************************************************************************
 * BROM Built-In Functions													*
 ****************************************************************************/

#define	brom_memcpy(a,b,c)  	((void* (*)(void*, void*, size_t))0x41000058)((a),(b),(c))
#define	brom_memset(a,b,c)  	((void* (*)(void*, int,   size_t))0x41000150)((a),(b),(c))

#define	brom_get_cycle()  		__get_rv_cycle()

//int32_t brom_flash_sector_erase(spi_info_t *spi_info,uint32_t addr,uint32_t timeout)
#define	brom_flash_sector_erase(a,b,c)	((int32_t (*)(void *,uint32_t,uint32_t))0x41000244)((a),(b),(c))

//int32_t brom_flash_page_program(spi_info_t *spi_info,uint32_t addr,uint8_t *pbuf,uint32_t len,uint32_t timeout)
#define	brom_flash_page_program(a,b,c,d,e)	((int32_t (*)(void *,uint32_t,uint8_t *,uint32_t,uint32_t))0x410002e8)((a),(b),(c),(d),(e))

/****************************************************************************
 * Runtime Library (pxrt) Functions											*
 ****************************************************************************/

extern void * memcpy (void *__restrict, const void *__restrict, size_t);
extern void * memset (void *, int, size_t);
extern size_t strlen(const char *s);
extern int strcmp (const char* str1, const char* str2);
extern char* strcpy(char* destination, const char* source);
extern int strncmp(const char *str1, const char *str2, size_t n);

extern int kss_printf(const char *format, ...);
extern void kss_console_uart_init(u32 ch, u32 baud, u32 pin, u32 mfp);

/****************************************************************************
 * CSR Operations															*
 ****************************************************************************/

#define	csr_read(csr)			__RV_CSR_READ(csr)
#define	csr_write(csr,val)		__RV_CSR_WRITE(csr,val)
#define	csr_swap(csr,val)		__RV_CSR_SWAP(csr, val)
#define	csr_read_set(csr,val)	__RV_CSR_READ_SET(csr,val)
#define	csr_set(csr,val)		__RV_CSR_SET(csr,val)
#define	csr_read_clear(csr,val)	__RV_CSR_READ_CLEAR(csr,val)
#define	csr_clear(csr,val)		__RV_CSR_CLEAR(csr,val)

/****************************************************************************
 * IRQ Operations															*
 ****************************************************************************/

#define global_irq_enable()		__enable_irq()
#define global_irq_disable()	__disable_irq()

#define cpu_enter_critical()\
		u32 mstatus;\
		do {\
			mstatus = csr_read(CSR_MSTATUS);\
			global_irq_disable();\
		} while(0)
#define cpu_exit_critical()		do {csr_write(CSR_MSTATUS,mstatus);} while(0)

#define	nested_irq_enter()\
		u32 mepc,mcause,msubm,nr0h,nr0l;\
		do {\
			mepc=csr_read(CSR_MEPC);\
			mcause=csr_read(CSR_MCAUSE);\
			msubm=csr_read(CSR_MSUBM);\
			__asm volatile (\
						".insn r 0x5b, 0x6, 0xc, %0, zero, zero\n\t"  /*# %0 = nr0[63:32]*/ \
						".insn r 0x5b, 0x6, 0x8, %1, zero, zero\n\t" /*# %1 = nr0[31:0]*/ \
						: "=&r"(nr0h),"=&r"(nr0l)\
						: \
						);\
			__enable_irq();\
		} while(0)

#define	nested_irq_exit()\
		do {\
			__disable_irq();\
			csr_write(CSR_MEPC,mepc);\
			csr_write(CSR_MCAUSE,mcause);\
			csr_write(CSR_MSUBM,msubm);\
			__asm volatile(\
						".insn r 0x5b, 0x3, 0x14, zero, %1, %0 \n\t" /* # nr0 = r64.t32(%0):r64.b32(%1)*/ \
						: \
						:"r"(nr0h),"r"(nr0l)\
						);\
		} while(0)

static __inline uint32_t global_irq_nested_disable() {return csr_read_clear(CSR_MSTATUS, MSTATUS_MIE);}
static __inline void global_irq_nested_enable(uint32_t level) {csr_write(CSR_MSTATUS, level);}

/****************************************************************************
 * Section Placement & Optimization Keywords								*
 ****************************************************************************/

#define	AT_IRAM					__attribute__((section (".iram"), aligned(4), optimize("Os")))
#define	AT_DX					__attribute__((section (".dx"), aligned(4), optimize("Os")))
#define AT_PARAM				__attribute__((section (".param")))
#define AS_DRIVER				__attribute__((aligned(4), optimize("Os")))
#define AS_ISR					__attribute__((interrupt, aligned(4)))
#define	AS_FAST_CODE			__attribute__((section (".fastcode"), aligned(4), optimize("Os")))

#define NORC_CODE_CACHE_ADDR 			0x48000000uL
#define NORC_CODE_CACHE_BYPASS_ADDR		0x4C000000uL
#define NORC_CODE_UNCACHE_ADDR			0x58000000uL
#define NORC_CODE_UNCACHE_SINGLE_ADDR	0x5C000000uL

#define NORC_DATA_CACHE_ADDR 			0x68000000uL
#define NORC_DATA_CACHE_BYPASS_ADDR		0x6C000000uL
#define NORC_DATA_UNCACHE_ADDR			0x78000000uL
#define NORC_DATA_UNCACHE_SINGLE_ADDR	0x7C000000uL

#define NORC_CODE_CACHE(addr)			(((addr)&0x00ffffffuL)|NORC_CODE_CACHE_ADDR)
#define NORC_CODE_CACHE_BYPASS(addr)	(((addr)&0x00ffffffuL)|NORC_CODE_CACHE_BYPASS_ADDR)
#define NORC_CODE_UNCACHE(addr)			(((addr)&0x00ffffffuL)|NORC_CODE_UNCACHE_ADDR)
#define NORC_CODE_UNCACHE_SINGLE(addr)	(((addr)&0x00ffffffuL)|NORC_CODE_UNCACHE_SINGLE_ADDR)

#define NORC_DATA_CACHE(addr)			(((addr)&0x00ffffffuL)|NORC_DATA_CACHE_ADDR)
#define NORC_DATA_CACHE_BYPASS(addr)	(((addr)&0x00ffffffuL)|NORC_DATA_CACHE_BYPASS_ADDR)
#define NORC_DATA_UNCACHE(addr)			(((addr)&0x00ffffffuL)|NORC_DATA_UNCACHE_ADDR)
#define NORC_DATA_UNCACHE_SINGLE(addr)	(((addr)&0x00ffffffuL)|NORC_DATA_UNCACHE_SINGLE_ADDR)

#define NORC_CACHE_ADDR_PREFIX 			0x48000000uL
#define NORC_CACHE_BYPASS_ADDR_PREFIX	0x4C000000uL
#define NORC_UNCACHE_ADDR_PREFIX		0x58000000uL
#define NORC_UNCACHE_SINGLE_ADDR_PREFIX	0x5C000000uL

#define NORC_CACHE_ADDR(addr)			(((addr)&0x00ffffffuL)|NORC_CODE_CACHE_ADDR_PREFIX)
#define NORC_CACHE_BYPASS_ADDR(addr)	(((addr)&0x00ffffffuL)|NORC_CODE_CACHE_BYPASS_ADDR_PREFIX)
#define NORC_UNCACHE_ADDR(addr)			(((addr)&0x00ffffffuL)|NORC_CODE_UNCACHE_ADDR_PREFIX)
#define NORC_UNCACHE_SINGLE_ADDR(addr)	(((addr)&0x00ffffffuL)|NORC_CODE_UNCACHE_SINGLE_ADDR_PREFIX)


#endif	/* __PLATFORM_H__ */
