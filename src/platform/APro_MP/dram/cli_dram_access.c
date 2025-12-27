#include <soc.h>
#include <cli/cli_util.h>
#include <cli/cli_access.h>

#ifndef SECTION_CLI_ACCESS
#define SECTION_CLI_ACCESS
#endif

extern void dram_setup(void);

SECTION_CLI_ACCESS cli_cmd_ret_t
cli_ddr_setup(const void *user, u32_t argc, const char *argv[]) {
    dram_setup();
	return CCR_OK;
}
