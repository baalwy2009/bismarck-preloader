#include <misc/osc.h>

void osc_init(otto_soc_context_t *otto_sc) {
	memcpy((void *)&otto_sc->cg_mhz, (void *)&cg_info_query.dev_freq, sizeof(otto_sc->cg_mhz));

	/* SRAM *MUST* be aval., since there might be SNAF patch func. in it.
	   As a reuslt, need not deep copy. */
	otto_sc->snaf_info = &plr_spi_nand_flash_info;
	return;
}
