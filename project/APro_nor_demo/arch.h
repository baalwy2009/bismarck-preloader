/*
 * arch.h for project/APro_nor_demo
 */

#ifdef OTTO_PROJECT_FPGA
	#define KEEP_TIMEOUT_MONITOR
#endif

//For PLR-CLI's high memory test
#define USING_MEM_ZONE

//For enable UART IO
#define UART_IO_EN() RMOD_IO_MODE_EN(uart0_en, 1)


