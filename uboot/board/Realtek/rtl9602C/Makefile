include $(TOPDIR)/config.mk

OTTO_PLAT_DIR    := $(TOPDIR)/../src/platform/9602C/
OTTO_MISC_SET_H  := $(TOPDIR)/include/asm/arch/misc_setting.h
LIB	= $(obj)lib$(BOARD).o
COBJS := $(BOARD).o board_cmd.o bus_traffic_generator.o
SOBJS :=

ifdef CONFIG_CMD_DRAM_TEST
COBJS += memctl_dram.o
endif

ifdef CONFIG_CMD_FLASH_TEST
COBJS += memctl_flash.o
CFLAGS += '-DFLASHBASE=0x94000000'
endif

ifdef CONFIG_CMD_SNAF_TEST
COBJS += mem_snaf_test.o
endif
ifdef CONFIG_CMD_CONCURENT_BTG_TEST
COBJS += concurrent_test.o
endif

.PHONY : $(subdir)

SRCS	:= $(SOBJS:.o=.S) $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(LIBOBJS) $(COBJS))
SOBJS	:= $(addprefix $(obj),$(SOBJS))

#CFLAGS_board/Realtek/rtl9602C := -mlong-calls

all:	$(subdir) $(LIB)

$(LIB):	$(OBJS) $(SOBJS)
	$(call cmd_link_o_target, $(OBJS) $(SOBJS))

$(subdir):
	$(MAKE) -C $@ all
header_sync:
	@$(call get_otto_file, $(OTTO_MISC_SET_H), $(OTTO_PLAT_DIR)/misc/misc_setting.h)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################
