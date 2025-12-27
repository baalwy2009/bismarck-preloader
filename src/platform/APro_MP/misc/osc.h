#ifndef __OTTO_SOC_CONTEXT_H__
#define __OTTO_SOC_CONTEXT_H__ 1

#include <cross_env.h>

#if defined(CONFIG_OTTO_SPI_NAND_FLASH) || defined(CONFIG_CMD_NAND) || defined(CONFIG_CMD_SPI_NAND)
#include <spi_nand/spi_nand_struct.h>
#define OSC_WITH_NAND_INFO
#endif

typedef struct {
        cg_dev_freq_t cg_mhz;
#ifdef OSC_WITH_NAND_INFO
            spi_nand_flash_info_t *snaf_info;
#endif
                char *board_prompt;
} otto_soc_context_t;

extern otto_soc_context_t otto_sc;

void osc_init(otto_soc_context_t *);
#endif

