#include <misc/osc.h>

void osc_init(otto_soc_context_t *otto_sc) {
	memcpy((void *)&otto_sc->cg_mhz, (void *)&cg_cur_query, sizeof(otto_sc->cg_mhz));
	return;
}
