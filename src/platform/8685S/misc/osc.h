#ifndef __OTTO_SOC_CONTEXT_H__
#define __OTTO_SOC_CONTEXT_H__ 1

#include <cross_env.h>

typedef struct {
	cg_dev_freq_t cg_mhz;

	/* SRAM *MUST* be aval., since there might be SNAF patch func. in it.
	   As a reuslt, need not deep copy. */
	spi_nand_flash_info_t *snaf_info;
} otto_soc_context_t;

extern otto_soc_context_t otto_sc;

void osc_init(otto_soc_context_t *);
#endif
