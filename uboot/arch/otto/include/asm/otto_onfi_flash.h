#ifndef OTTO_ONFI_FLASH_H
#define OTTO_ONFI_FLASH_H

typedef struct _onfi_info_s{
    uint32_t id;
    uint32_t cs_count;
    uint32_t chip_size;     // unit: byte
    uint32_t block_size;    // unit: byte
    uint32_t page_size;
    uint32_t oob_size;
    uint32_t spare_size;
    uint32_t block_count;    
    uint32_t page_count;
}_onfi_info_t;

#endif
