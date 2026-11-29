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
	char *end;
	unsigned long value;

	if (!strncasecmp(p, "gpio", 4))
		p += 4;

	while (*p == '_' || *p == '-' || *p == ' ')
		p++;

	if (*p < '0' || *p > '9')
		return -1;

	value = simple_strtoul(p, &end, 0);
	if (*end || value >= RTK_GPIO_NUM)
		return -1;

	*gpio = value;

	return 0;
}

static const char *rtk_gpio_label(unsigned int gpio)
{
	switch (gpio) {
	case 0:
		return "i2c-scl";
	case 1:
		return "i2c-sda";
	case 2:
	case 3:
	case 5:
	case 10:
	case 15:
	case 16:
	case 28:
	case 30:
		return "eth-led";
	case 25:
		return "stock-init";
	case 34:
		return "wps-button";
	case 37:
		return "reset-button";
	case 39:
		return "pcie1-reset";
	case 40:
		return "pcie0-reset";
	case 56:
		return "wps-led";
	default:
		return NULL;
	}
}

static void rtk_gpio_show(unsigned int gpio)
{
	const char *label = rtk_gpio_label(gpio);

	printf("gpio %u: en=%d dir=%s data=%d%s%s\n", gpio,
	       rtk_gpio_is_enabled(gpio),
	       rtk_gpio_get_dir(gpio) ? "out" : "in",
	       rtk_gpio_read(gpio),
	       label ? "  " : "", label ? label : "");
}

static void rtk_gpio_show_all(void)
{
	unsigned int gpio;

	for (gpio = 0; gpio < RTK_GPIO_NUM; gpio++)
		rtk_gpio_show(gpio);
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
		if (!strcmp(argv[2], "-a") || !strcmp(argv[2], "all")) {
			rtk_gpio_show_all();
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
	"status -a|all          - show all 96 pins with board labels\n"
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
