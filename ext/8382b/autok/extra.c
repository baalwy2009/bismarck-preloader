#include <soc.h>
#include <extra.h>

void puthex(int hex) {
	printf("%x", hex);
	return;
}

int xlat_dram_size_num(void) {
	/* to be impl.
	   size_idx = 0:16MB  1:32MB  2:64MB  3:128MB  4:256MB  5:512MB  6:1GB -9=NA */

	return -9;
}
