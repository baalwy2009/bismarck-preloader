#include <soc.h>

void _1004K_L1_DCache_flush(void){
	writeback_invalidate_dcache_all();
	return;
}

void _1004K_L1_ICache_flush(void){
	invalidate_icache_all();
}

#ifdef L1$_MINV
void _1004K_L1_DCache_invalidate(void){
	invalidate_dcache_all();
	return;
}

void _1004K_L1_ICache_invalidate(void){
	invalidate_icache_all();
	return;
}
#endif

void flush_l1cache(void) {
    _1004K_L1_DCache_flush();
    _1004K_L1_ICache_flush();
}

void mips_cache_flush(void) {
	flush_l1cache();
}
