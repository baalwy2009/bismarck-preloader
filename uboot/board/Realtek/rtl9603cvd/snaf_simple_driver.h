#ifndef __SNAF_SIMPLE_DRIVER_H__
#define __SNAF_SIMPLE_DRIVER_H__ 1

#define SNAF_SIO (0)
#define SNAF_DIO (1)
#define SNAF_QIO (2)

void snafsd_cs(char _cs, char _cs_status);
void snafsd_write(uint32_t _io, uint32_t _len, uint32_t _data);
uint32_t snafsd_read(uint32_t _io, uint32_t _len);
uint32_t snafsd_dma_read(uint32_t _io, uint32_t _addr, uint32_t _len);

#define NULL ((void *)0)

#endif
