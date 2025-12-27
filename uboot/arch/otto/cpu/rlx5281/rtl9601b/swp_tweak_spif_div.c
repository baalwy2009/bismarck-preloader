#include <osc.h>
#include <nor_spi/nor_spif_register.h>

//this can only be run after "swp_flash_init()"
static void swp_tweak_spif_div(void) {
#define RFLD_LX_CLK_PLL(x) (((*((volatile uint32_t *)0xb8000228)) >> 8) & 0xf)
	uint32_t spif_mhz;

	/* printf("II: SPIF %dMHz(%d/%d) -> ", */
	/* 			 otto_sc.cg_mhz.spif_mhz, */
	/* 			 RFLD_LX_CLK_PLL(spi_flash_clk_div), */
	/* 			 RFLD_SFCR(spi_clk_div)); */

	RMOD_SFCR(spi_clk_div, otto_sc.spif_div);

	spif_mhz = (RFLD_SFCR(spi_clk_div) + 1)*2;
	spif_mhz = 1000 / (RFLD_LX_CLK_PLL(spi_flash_clk_div) + 2) / spif_mhz;
	otto_sc.cg_mhz.spif_mhz = spif_mhz;

	/* printf("%dMHz(%d/%d)\n", */
	/* 			 spif_mhz, */
	/* 			 RFLD_LX_CLK_PLL(spi_flash_clk_div), */
	/* 			 RFLD_SFCR(spi_clk_div)); */

	return;
}
PATCH_REG(swp_tweak_spif_div, 2);
