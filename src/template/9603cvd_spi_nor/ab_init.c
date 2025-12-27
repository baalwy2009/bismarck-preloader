/* Including tlzma.h to automatically enable LZMA */
#include <lib/lzma/tlzma.h>
#include <lib/lzma/LzmaDec.h>

u32_t util_ms_accumulator SECTION_SDATA = 0;

SECTION_RECYCLE void plr_funcptr_init(void) {
#ifdef HAS_LIB_LZMA
	_lzma_decode = LzmaDecode;
#endif

	return;
}
REG_INIT_FUNC(plr_funcptr_init, 5);

SECTION_RECYCLE void
timer_init(void) {
	otto_lx_timer_init(TIMER_FREQ_MHZ);
	return;
}
REG_INIT_FUNC(timer_init, 5);
