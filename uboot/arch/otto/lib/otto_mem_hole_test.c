#include <soc.h>
#include <command.h>
#include <stdint.h>

int mh_test(void) {
	uint32_t addr, ret;

	addr = 0xb8000000;
	puts("II: testing ");
	while (addr < 0xbd000000) {
		if ((addr % 0x10000) == 0) {
			printf("%x... ", addr);
		}
		ret = REG32(addr);
		addr += 0x100;
	}
	return 0;
}

int do_mh_test (cmd_tbl_t *cmdtp, int flag, int argc, char * const argv[]) {
	return mh_test();
}

U_BOOT_CMD(
	mhole_test, 1, 1, do_mh_test,
	"do memory hole test",
	""
	);
