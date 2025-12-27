#ifndef __EXTRA_H__
#define __EXTRA_H__

#define USE_OTTO_CG_FUNCTION 1

#define NA (0x4E41)
typedef enum {
	SIZE_128Mb = 0,
	SIZE_256Mb = 1,
	SIZE_512Mb = 2,
	SIZE_1Gb   = 3,
	SIZE_2Gb   = 4,
	SIZE_4Gb   = 5,
	SIZE_8Gb   = 6,
	SIZE_NA    = 0x4E41,
} memory_size_mapping_t;

void puthex(int);
int xlat_dram_size_num(void);

#endif
