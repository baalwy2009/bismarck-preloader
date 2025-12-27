#include <util.h>

SECTION_RECYCLE void ctrl_ip_existence(void)
{
    REG32(0xB8000600) = (1<<1);
    REG32(0xB800063C) = (1<<4);
    return;
}

REG_INIT_FUNC(ctrl_ip_existence, 2);

