#include <common.h>

#ifdef CONFIG_GF1216_BOARD_LED
extern void swp_gpioMode (int gpio_num, int gpio_dir);
extern void swp_gpioData(int gpio_num, int gpio_data);
#endif

void otto_bootm_error_handler(void) {
#ifdef CONFIG_GF1216_BOARD_LED
	printf("boot error led behavior!!!\n");
	swp_gpioMode(32, 1);//output
	swp_gpioData(32, 0);
#endif

	return;
}

