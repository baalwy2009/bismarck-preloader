#ifndef _OTTO_UTIL_H_
#define _OTTO_UTIL_H_

#define DATA_ALIGNED32 __attribute__((aligned(32))) __attribute__ ((section (".data.aligned32")))

uint32_t spi_nand_block_size(void);
uint32_t spi_nand_page_size(void);
uint32_t onfi_page_size(void);
#endif
