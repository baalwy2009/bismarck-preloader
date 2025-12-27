#include <common.h>
#include <osc.h>

#ifndef SECTION_CLOCK_GEN
	#define SECTION_CLOCK_GEN
#endif

SECTION_CLOCK_GEN
u32_t cg_query_freq(u32_t dev_type) {
	return CG_QUERY_FREQUENCY(dev_type, ((cg_dev_freq_t *)(&otto_sc.cg_mhz)));
};
