/*
 *  Startup Code for MIPS32 CPU-core
 *
 *  Copyright (c) 2003	Wolfgang Denk <wd@denx.de>
 *
 * See file CREDITS for list of people who contributed to this
 * project.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston,
 * MA 02111-1307 USA
 */

#include <asm/regdef.h>
#include <configs/autoconf.h>

#define C0_MVPCONF0 $0, 2
#define C0_TCBIND $2, 2
#define C0_COUNT $9
#define C0_COMPARE $11
#define C0_STATUS $12
#define C0_CAUSE $13
#define C0_EBASE $15, 1
#define C0_CONFIG $16
#define C0_WATCHLO $18
#define C0_WATCHLO1 $18, 1
#define C0_WATCHLO2 $18, 2
#define C0_WATCHLO3 $18, 3
#define C0_WATCHHI $19
#define C0_WATCHHI1 $19, 1
#define C0_WATCHHI2 $19, 2
#define C0_WATCHHI3 $19, 3
#define C0_TAGLO $28
#define C0_DTAGLO $28, 2
#define C0_DTAGHI $29, 2

#define RVECENT(f,n) \
   b f; nop
#define XVECENT(f,bev) \
   b f     ;           \
   li k0,bev

	.set noreorder

	.globl _start
	.text
_start:
	RVECENT(reset,0)	/* U-boot entry point */
	RVECENT(reset,1)	/* software reboot */
	RVECENT(romReserved,2)
	RVECENT(romReserved,3)
	RVECENT(romReserved,4)
	RVECENT(romReserved,5)
	RVECENT(romReserved,6)
	RVECENT(romReserved,7)
	RVECENT(romReserved,8)
	RVECENT(romReserved,9)
	RVECENT(romReserved,10)
	RVECENT(romReserved,11)
	RVECENT(romReserved,12)
	RVECENT(romReserved,13)
	RVECENT(romReserved,14)
	RVECENT(romReserved,15)
	RVECENT(ramExcHandle,0x80)
	RVECENT(romReserved,17)
	RVECENT(romReserved,18)
	RVECENT(romReserved,19)
	RVECENT(romReserved,20)
	RVECENT(romReserved,21)
	RVECENT(romReserved,22)
	RVECENT(romReserved,23)
	RVECENT(romReserved,24)
	RVECENT(romReserved,25)
	RVECENT(romReserved,26)
	RVECENT(romReserved,27)
	RVECENT(romReserved,28)
	RVECENT(romReserved,29)
	RVECENT(romReserved,30)
	RVECENT(romReserved,31)
	RVECENT(romReserved,32)
	RVECENT(romReserved,33)
	RVECENT(romReserved,34)
	RVECENT(romReserved,35)
	RVECENT(romReserved,36)
	RVECENT(romReserved,37)
	RVECENT(romReserved,38)
	RVECENT(romReserved,39)
	RVECENT(romReserved,40)
	RVECENT(romReserved,41)
	RVECENT(romReserved,42)
	RVECENT(romReserved,43)
	RVECENT(romReserved,44)
	RVECENT(romReserved,45)
	RVECENT(romReserved,46)
	RVECENT(romReserved,47)
	RVECENT(romReserved,48)
	RVECENT(romReserved,49)
	RVECENT(romReserved,50)
	RVECENT(romReserved,51)
	RVECENT(romReserved,52)
	RVECENT(romReserved,53)
	RVECENT(romReserved,54)
	RVECENT(romReserved,55)
	RVECENT(romReserved,56)
	RVECENT(romReserved,57)
	RVECENT(romReserved,58)
	RVECENT(romReserved,59)
	RVECENT(romReserved,60)
	RVECENT(romReserved,61)
	RVECENT(romReserved,62)
	RVECENT(romReserved,63)
	XVECENT(romExcHandle,0x200)	/* bfc00200: R4000 tlbmiss vector */
	RVECENT(romReserved,65)
	RVECENT(romReserved,66)
	RVECENT(romReserved,67)
	RVECENT(romReserved,68)
	RVECENT(romReserved,69)
	RVECENT(romReserved,70)
	RVECENT(romReserved,71)
	RVECENT(romReserved,72)
	RVECENT(romReserved,73)
	RVECENT(romReserved,74)
	RVECENT(romReserved,75)
	RVECENT(romReserved,76)
	RVECENT(romReserved,77)
	RVECENT(romReserved,78)
	RVECENT(romReserved,79)
	XVECENT(romExcHandle,0x280)	/* bfc00280: R4000 xtlbmiss vector */
	RVECENT(romReserved,81)
	RVECENT(romReserved,82)
	RVECENT(romReserved,83)
	RVECENT(romReserved,84)
	RVECENT(romReserved,85)
	RVECENT(romReserved,86)
	RVECENT(romReserved,87)
	RVECENT(romReserved,88)
	RVECENT(romReserved,89)
	RVECENT(romReserved,90)
	RVECENT(romReserved,91)
	RVECENT(romReserved,92)
	RVECENT(romReserved,93)
	RVECENT(romReserved,94)
	RVECENT(romReserved,95)
	XVECENT(romExcHandle,0x300)	/* bfc00300: R4000 cache vector */
	RVECENT(romReserved,97)
	RVECENT(romReserved,98)
	RVECENT(romReserved,99)
	RVECENT(romReserved,100)
	RVECENT(romReserved,101)
	RVECENT(romReserved,102)
	RVECENT(romReserved,103)
	RVECENT(romReserved,104)
	RVECENT(romReserved,105)
	RVECENT(romReserved,106)
	RVECENT(romReserved,107)
	RVECENT(romReserved,108)
	RVECENT(romReserved,109)
	RVECENT(romReserved,110)
	RVECENT(romReserved,111)
	XVECENT(romExcHandle,0x380)	/* bfc00380: R4000 general vector */
	RVECENT(romReserved,113)
	RVECENT(romReserved,114)
	RVECENT(romReserved,115)
	RVECENT(romReserved,116)
	RVECENT(romReserved,116)
	RVECENT(romReserved,118)
	RVECENT(romReserved,119)
	RVECENT(romReserved,120)
	RVECENT(romReserved,121)
	RVECENT(romReserved,122)
	RVECENT(romReserved,123)
	RVECENT(romReserved,124)
	RVECENT(romReserved,125)
	RVECENT(romReserved,126)
	RVECENT(romReserved,127)

#include "soc_init.H"

	/* We hope there are no more reserved vectors!
	 * 128 * 8 == 1024 == 0x400
	 * so this is address R_VEC+0x400 == 0xbfc00400
	 */
	.align 4
reset:
#if (CONFIG_MP_UTILS == 1)
	// set SP basing on CPU ID, will be override if CPU0
	jal  mp_cpuid
	nop
        
        move k1, a0
	move a0, v0
	jal  mp_get_sp
	move s0, v0
	move sp, v0
        move a0, k1

	bnez s0, _mpcntl_cpu_init_uncached
	nop
#endif
	la   t9, soc_init
	li   sp, CONFIG_SYS_TEXT_BASE - 8
	j    t9
	nop

/* Exception handlers. */
romReserved:
	b       romReserved
	nop

romExcHandle:
	b       romExcHandle
	nop

ramExcHandle:
	b       ramExcHandle
	nop

#if (CONFIG_MP_UTILS == 1)
/* multicore env. init. */
_mpcntl_cpu_init_uncached:
	lui  v0, 0xa000
	lui  v1, 0xcafe
	sw   v1, 0(v0)
	nop

	//CP0 init
	mtc0 zero, C0_COUNT
	lui  v0, 0x0040
	ori  v0, 0x0404
	mtc0 v0, C0_STATUS
	mtc0 zero, C0_WATCHLO
	mtc0 zero, C0_WATCHLO1
	mtc0 zero, C0_WATCHLO2
	mtc0 zero, C0_WATCHLO3
	li v0, 0x7
	mtc0 v0, C0_WATCHHI
	mtc0 v0, C0_WATCHHI1
	mtc0 v0, C0_WATCHHI2
	mtc0 v0, C0_WATCHHI3
	mtc0 zero, C0_CAUSE
	mtc0 zero, C0_COMPARE
	ehb

	//only VPE0 init cache, check TCBIND.curvpe for VPE ID.
	mfc0 v0, C0_TCBIND
	andi v0, 0xf
	bnez v0, _mpcntl_cpu_init_done
	nop

	/* icache init. */
	mtc0 zero, C0_TAGLO
	lui  v0, 0x8000
	lui  v1, 0x8001
_reset_next_itag:
	cache 0x8, 0(v0)
	bne  v0, v1, _reset_next_itag
	addi v0, 0x20

	/* set C0_CONFIG.k0 to enable CCA. */
	mfc0 v0, C0_CONFIG
	li   v1, 0x5
	ins  v0, v1, 0, 3
	mtc0 v0, C0_CONFIG
	ehb

	/* run on icache to init dcache */
	la   v0, _mpcntl_cpu_init_cached
	jr   v0
	nop
_mpcntl_cpu_init_cached:
	mtc0 zero, C0_DTAGLO
	mtc0 zero, C0_DTAGHI
	lui  v0, 0x8000
	lui  v1, 0x8001
_reset_next_dtag:
	cache 0x9, 0(v0)
	bne  v0, v1, _reset_next_dtag
	addi v0, 0x20

	jal  mpcntl_join_domain
	nop

	/* init other VPEs */
	mfc0 a0, C0_MVPCONF0
	ext  a0, a0, 10, 4
	addi a0, 1
	la   v0, mpcntl_init_other_vpes
	jalr v0
	nop

_mpcntl_cpu_init_done:
	/* set C0_CONFIG.k0 to enable CCA. */
	mfc0 v0, C0_CONFIG
	li   v1, 0x5
	ins  v0, v1, 0, 3
	mtc0 v0, C0_CONFIG
	ehb

	la   v0, mpcntl_func_dispatcher
	jr   v0
	nop
#endif
