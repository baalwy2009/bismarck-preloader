#ifndef __MEM_PLAT_SETTING_H__
#define __MEM_PLAT_SETTING_H__ 1

typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

typedef struct {
	uint16_t mhz;
	uint32_t pll0;
	uint32_t pll1;
	uint32_t pll2;
	uint32_t pll3;
} mem_pll_info_t;

extern mem_pll_info_t ddr2_pll[];
extern mem_pll_info_t ddr3_pll[];

extern void memcntlr_plat_preset(void);
extern void memcntlr_plat_postset(void);
#endif
