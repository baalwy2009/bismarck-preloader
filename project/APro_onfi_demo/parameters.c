// This file is used to store parameters for DDR, and/or flash
#include <util.h>
#define DONT_DECLAIRE__SOC_SYMBOLS
#include <cg/cg.h>
#include <uart/uart.h>
#include <plr_sections.h>
#include <symb_define.h>
#include <onfi/onfi_struct.h>

extern init_table_entry_t start_of_init_func_table, end_of_init_func_table;
extern symbol_table_entry_t start_of_symble_table, end_of_symble_table;
extern unsigned int lma_offset_before_mapped_area;
extern void plr_tlb_miss_isr(void);

#ifndef SECTION_SOC
    #define SECTION_SOC         SECTION_SOC_STRU
#endif 

onfi_model_info_t onfi_plr_model_info SECTION_SDATA;
onfi_info_t onfi_plr_info SECTION_SDATA ={
    .id_code = 0,
    ._num_block = 0,
    ._num_page_per_block = 0,
    ._page_size = 0,
    ._spare_size = 0,
    ._oob_size = 0,
    ._ecc_ability = 0,
    ._ecc_encode = VZERO,
    ._ecc_decode = VZERO,
    ._reset = VZERO,
    ._model_info = &onfi_plr_model_info,
};

soc_t _soc SECTION_SOC = {
    .bios={
        .header= {
            .signature=SIGNATURE_PLR_FL,
            .version=PLR_VERSION,
            .export_symb_list=&start_of_symble_table,
            .end_of_export_symb_list=&end_of_symble_table,
            .init_func_list=&start_of_init_func_table,
            .end_of_init_func_list=&end_of_init_func_table,
        },
        .isr=plr_tlb_miss_isr,
        .size_of_plr_load_firstly=(u32_t)&lma_offset_before_mapped_area,
        .uart_putc=VZERO,
        .uart_getc=VZERO,
        .uart_tstc=VZERO,
        .dcache_writeback_invalidate_all=VZERO,
        .icache_invalidate_all=VZERO,
    },
    .flash_info.onfi_info=&onfi_plr_info,
    .cid = 0, //This filed will be updated to the SCT
    .sid = 0, //This filed will be updated to "1" (IS_PRODUZIONE) if it is MP Chip
};


//*************************************
// CG: OCP, MEM, LX, UART Clock Setting 
//*************************************
#ifdef OTTO_PROJECT_FPGA
const u32_t lx_clk_dft SECTION_PARAMETERS = 30;

const cg_dev_freq_t cg_ddr2_proj_freq SECTION_PARAMETERS = {
    .cpu0_mhz = 40, 
    .cpu1_mhz = 40,
    .mem_mhz  = 40,
    .lx_mhz   = 30,
    .spif_mhz = 3
};
const cg_dev_freq_t cg_ddr3_proj_freq SECTION_PARAMETERS= {0};
#else
const cg_dev_freq_t cg_ddr2_proj_freq SECTION_PARAMETERS = {
    .cpu1_mhz = 500,
    .mem_mhz  = 525,
    .lx_mhz   = 200,
    .sram_mhz = 500
};

const cg_dev_freq_t cg_ddr3_proj_freq SECTION_PARAMETERS = {
    .cpu1_mhz = 500,
    .mem_mhz  = 600,
    .lx_mhz   = 200,
    .sram_mhz = 500
};
const u32_t lx_clk_dft SECTION_PARAMETERS = LX_PLL_DEFAULT;
#endif


const uart_parameter_t uart_info SECTION_PARAMETERS = {
        .uid = 0,
        .baud = 115200,//1500000,
};

symb_idefine(boot_storage_type, SF_BOOT_STORAGE_TYPE, BOOT_FROM_ONFI);
