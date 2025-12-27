#define NAND_SPI_USE_SIO

#define _lplr_soc_t  (*(soc_t*)(OTTO_LPLR_ENTRY+OTTO_HEADER_OFFSET))
#define _lplr_bios   (_lplr_soc_t.bios)
#define _lplr_header (_lplr_bios.header)

