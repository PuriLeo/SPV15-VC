#include "kss.h"

#define LOG_TAG_CONST       EXCEPTION
#define LOG_TAG             "[exception]"
#include "log.h"
#include "app_config.h"

__WEAK AT_DX void trap_handler() {
	u32 mcause;
	u32 mepc;
	u32 mtval;
	mcause = csr_read(CSR_MCAUSE);
	mepc = csr_read(CSR_MEPC);
	mtval = csr_read(CSR_MTVAL);
	log_error("mcause: 0x%08x", mcause);
	log_error("mepc  : 0x%08x", mepc);
	log_error("mtval : 0x%08x", mtval);
	soc_reboot();
}

__attribute__((section (".dx"), interrupt, aligned(64), optimize("Os"))) void trap_entry(void)
{
	trap_handler();
}


