#include <common.h>
#include <command.h>
#include <soc.h>
#include <misc_setting.h>

#ifndef CONFIG_CMD_GPIO

#define RTK_GPIO_NUM		96
#define RTK_GPIO_BASE		0xB8003300
#define RTK_GPIO_EN_APRO	0xBB000038
#define RTK_GPIO_EN_9603CVD	0xBB00003C

static u32 rtk_gpio_group_reg(unsigned int gpio, u32 base, u32 off0, u32 off1, u32 off2)
{
	unsigned int group = gpio / 32;

	if (group == 0)
		return base + off0;
	if (group == 1)
		return base + off1;
	return base + off2;
}

static u32 rtk_gpio_dir_reg(unsigned int gpio)
{
	return rtk_gpio_group_reg(gpio, RTK_GPIO_BASE, 0x08, 0x24, 0x48);
}

static u32 rtk_gpio_dat_reg(unsigned int gpio)
{
	return rtk_gpio_group_reg(gpio, RTK_GPIO_BASE, 0x0C, 0x28, 0x4C);
}

static u32 rtk_gpio_en_base(void)
{
	if (OTTO_SID == PLR_SID_9603CVD)
		return RTK_GPIO_EN_9603CVD;

	return RTK_GPIO_EN_APRO;
}

static u32 rtk_gpio_en_reg(unsigned int gpio)
{
	return rtk_gpio_en_base() + ((gpio / 32) << 2);
}

static void rtk_gpio_enable(unsigned int gpio, int enable)
{
	u32 mask = 1u << (gpio % 32);

	if (enable)
		REG32(rtk_gpio_en_reg(gpio)) |= mask;
	else
		REG32(rtk_gpio_en_reg(gpio)) &= ~mask;
}

static int rtk_gpio_is_enabled(unsigned int gpio)
{
	return !!(REG32(rtk_gpio_en_reg(gpio)) & (1u << (gpio % 32)));
}

static void rtk_gpio_set_dir(unsigned int gpio, int output)
{
	u32 mask = 1u << (gpio % 32);

	if (output)
		REG32(rtk_gpio_dir_reg(gpio)) |= mask;
	else
		REG32(rtk_gpio_dir_reg(gpio)) &= ~mask;
}

static int rtk_gpio_get_dir(unsigned int gpio)
{
	return !!(REG32(rtk_gpio_dir_reg(gpio)) & (1u << (gpio % 32)));
}

static void rtk_gpio_write(unsigned int gpio, int value)
{
	u32 mask = 1u << (gpio % 32);

	if (value)
		REG32(rtk_gpio_dat_reg(gpio)) |= mask;
	else
		REG32(rtk_gpio_dat_reg(gpio)) &= ~mask;
}

static int rtk_gpio_read(unsigned int gpio)
{
	return !!(REG32(rtk_gpio_dat_reg(gpio)) & (1u << (gpio % 32)));
}

static int rtk_gpio_parse(const char *arg, unsigned int *gpio)
{
	const char *p = arg;

	if (!strncasecmp(p, "gpio", 4))
		p += 4;

	while (*p == '_' || *p == '-' || *p == ' ')
		p++;

	if (!*p)
		return -1;

	*gpio = simple_strtoul(p, NULL, 0);
	if (*gpio >= RTK_GPIO_NUM)
		return -1;

	return 0;
}

static void rtk_gpio_show(unsigned int gpio)
{
	printf("gpio %u: en=%d dir=%s data=%d\n", gpio,
	       rtk_gpio_is_enabled(gpio),
	       rtk_gpio_get_dir(gpio) ? "out" : "in",
	       rtk_gpio_read(gpio));
}

static void rtk_gpio_show_groups(void)
{
	unsigned int group;

	for (group = 0; group < 3; group++) {
		unsigned int first = group * 32;
		u32 en = REG32(rtk_gpio_en_base() + (group << 2));
		u32 dir = REG32(rtk_gpio_dir_reg(first));
		u32 dat = REG32(rtk_gpio_dat_reg(first));

		printf("gpio %2u-%2u: en=%08x dir=%08x dat=%08x\n",
		       first, first + 31, en, dir, dat);
	}
}

static void rtk_gpio_dump(void)
{
	unsigned int gpio;

	for (gpio = 0; gpio < RTK_GPIO_NUM; gpio++) {
		printf("%2u:%c%d%s", gpio,
		       rtk_gpio_get_dir(gpio) ? 'O' : 'I',
		       rtk_gpio_read(gpio),
		       ((gpio % 8) == 7) ? "\n" : "  ");
	}
}

static int do_rtk_gpio(cmd_tbl_t *cmdtp, int flag, int argc, char * const argv[])
{
	unsigned int gpio;
	const char *cmd;
	int value;

	if (argc < 2)
		return CMD_RET_USAGE;

	cmd = argv[1];

	if (!strcmp(cmd, "status") || !strcmp(cmd, "show")) {
		if (argc < 3) {
			rtk_gpio_show_groups();
			return 0;
		}
		if (rtk_gpio_parse(argv[2], &gpio))
			return CMD_RET_USAGE;
		rtk_gpio_show(gpio);
		return 0;
	}

	if (!strcmp(cmd, "dump")) {
		rtk_gpio_dump();
		return 0;
	}

	if (argc < 3)
		return CMD_RET_USAGE;

	if (rtk_gpio_parse(argv[2], &gpio))
		return CMD_RET_USAGE;

	if (!strcmp(cmd, "input") || !strcmp(cmd, "in")) {
		rtk_gpio_enable(gpio, 1);
		rtk_gpio_set_dir(gpio, 0);
		printf("gpio %u: input, data=%d\n", gpio, rtk_gpio_read(gpio));
		return 0;
	}

	if (!strcmp(cmd, "set") || !strcmp(cmd, "clear")) {
		value = !strcmp(cmd, "set");
		if (value && argc > 3)
			value = !!simple_strtoul(argv[3], NULL, 0);
		rtk_gpio_enable(gpio, 1);
		rtk_gpio_write(gpio, value);
		rtk_gpio_set_dir(gpio, 1);
		printf("gpio %u: output, data=%d\n", gpio, rtk_gpio_read(gpio));
		return 0;
	}

	if (!strcmp(cmd, "toggle")) {
		value = !rtk_gpio_read(gpio);
		rtk_gpio_enable(gpio, 1);
		rtk_gpio_write(gpio, value);
		rtk_gpio_set_dir(gpio, 1);
		printf("gpio %u: output, data=%d\n", gpio, rtk_gpio_read(gpio));
		return 0;
	}

	if (!strcmp(cmd, "dir") || !strcmp(cmd, "direction")) {
		if (argc < 4)
			return CMD_RET_USAGE;
		if (!strcmp(argv[3], "in") || !strcmp(argv[3], "input")) {
			value = 0;
		} else if (!strcmp(argv[3], "out") || !strcmp(argv[3], "output")) {
			value = 1;
		} else {
			value = !!simple_strtoul(argv[3], NULL, 0);
		}
		rtk_gpio_enable(gpio, 1);
		rtk_gpio_set_dir(gpio, value);
		printf("gpio %u: dir=%s\n", gpio, value ? "out" : "in");
		return 0;
	}

	if (!strcmp(cmd, "get") || !strcmp(cmd, "read")) {
		printf("gpio %u: dir=%s data=%d\n", gpio,
		       rtk_gpio_get_dir(gpio) ? "out" : "in",
		       rtk_gpio_read(gpio));
		return 0;
	}

	if (!strcmp(cmd, "en") || !strcmp(cmd, "enable")) {
		if (argc < 4)
			return CMD_RET_USAGE;
		value = !!simple_strtoul(argv[3], NULL, 0);
		rtk_gpio_enable(gpio, value);
		printf("gpio %u: en=%d\n", gpio, rtk_gpio_is_enabled(gpio));
		return 0;
	}

	return CMD_RET_USAGE;
}

U_BOOT_CMD(
	gpio, 5, 1, do_rtk_gpio,
	"query and control RTL8198D GPIO pins",
	"status [pin]          - show group registers or one pin\n"
	"gpio dump               - dump all 96 pins\n"
	"gpio input <pin>        - configure input and read value\n"
	"gpio set <pin> [0|1]    - configure output (default 1)\n"
	"gpio clear <pin>        - configure output low\n"
	"gpio toggle <pin>       - toggle output value\n"
	"gpio dir <pin> <in|out> - change pin direction\n"
	"gpio get <pin>          - read pin direction/value\n"
	"gpio en <pin> <0|1>     - set switch-core GPIO enable bit"
);

#endif
