#ifdef CONFIG_CMD_SF
	/****** SPI NOR flash ******/
	#undef CONFIG_ENV_OFFSET
	#undef CONFIG_ENV_SIZE
	#undef CONFIG_ENV_OFFSET_REDUND

	#define CONFIG_ENV_OFFSET     0xA0000
	#define CONFIG_ENV_SIZE       0x10000
	#define CONFIG_ENV_OFFSET_REDUND 0xB0000
#elif defined (CONFIG_CMD_SPI_NAND)
	/****** SPI NAND flash ******/
	#undef CONFIG_ENV_SIZE
	#define CONFIG_ENV_SIZE       (0x20000) //(128 * 1024)
#elif defined (CONFIG_CMD_ONFI)
	/****** ONFI flash ******/
#endif

#undef CONFIG_SERVERIP
#define CONFIG_SERVERIP		192.168.1.66