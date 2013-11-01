/*
 * Clock setup for XYREF5430 board based on EXYNOS5430
 *
 * Copyright (C) 2012 Samsung Electronics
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

#include <config.h>
#include <version.h>
#include <asm/io.h>
#include <asm/arch/clock.h>
#include <asm/arch/power.h>
#include <asm/arch/cpu.h>
#include <asm/arch/gpio.h>
#include "setup.h"

#define Outp32(addr, data) (*(volatile u32 *)(addr) = (data))
#define Inp32(addr) ((*(volatile u32 *)(addr)))

void check_mux_stat(unsigned int addr, unsigned int mask_bit)
{
	volatile unsigned int mux_status;

	do {
		mux_status = (readl(addr) >> mask_bit) & 0x7;
	} while(mux_status >= 0x4);
}

void check_pll_unlock(unsigned int addr)
{
	volatile unsigned int pll_unlock;

	do {
		pll_unlock = (readl(addr) >> 29) & 0x1;
	} while(!pll_unlock);
}

static void clock_init_for_wakeup(void)
{
	volatile unsigned int regs;
	/* CLK_DIV_TOP3 */
	writel(0x00777777, 0x1003060c);
	/* CLK_MUX_ENABLE_TOP2 */
	writel(0x01111111, 0x10030308);
	/* CLK_MUX_ENABLE_TOP3 */
	writel(0x00011111, 0x1003030c);

	/* MIF */
	/* CLK_MUX_SEL_MIF0 */
	writel(0x0, 0x105B0200);
	/* CLK_MUX_STAT_MIF0 */
	check_mux_stat(0x105B0400, 0);
	check_mux_stat(0x105B0400, 4);
	check_mux_stat(0x105B0400, 8);
	check_mux_stat(0x105B0400, 12);

	/* PLL_LOCK */
	writel(0x000004B1, 0x105B0004);
	writel(0x00000321, 0x105B0000);
	writel(0x00000259, 0x105B000C);
	writel(0x00000321, 0x105B0008);
	/* MEM_PLL_CON0 */
	regs = (1 << 31) | (533 << 16) | (6 << 8) | (1 << 0);
	writel(regs, 0x105B0110);
	/* BUS_PLL_CON0 */
	regs = (1 << 31) | (311 << 16) | (4 << 8) | (1 << 0);
	writel(regs, 0x105B0100);
	/* BUS_DPLL_CON0 */
	regs = (1 << 31) | (100 << 16) | (3 << 8) | (0 << 0);
	writel(regs, 0x105B0130);
	/* MFC_PLL_CON0 */
	regs = (1 << 31) | (222 << 16) | (4 << 8) | (1 << 0);
	writel(regs, 0x105B0120);
	check_pll_unlock(0x105B0100);
	check_pll_unlock(0x105B0110);
	check_pll_unlock(0x105B0120);
	check_pll_unlock(0x105B0130);

	/* CLK_DIV_MIF0,1,2,3 */
	regs = (0 << 12) | (0 << 8) | (0 << 4) | (0 << 0);
	writel(regs, 0x105B0600);
	regs = (5 << 16) | (5 << 12) | (3 << 8) | (1 << 4) | (1 << 0);
	writel(regs, 0x105B0608);
	regs = (3 << 16) | (1 << 12) | (1 << 8) | (0 << 4) | (0 << 0);
	writel(regs, 0x105B0604);
	regs = (1 << 16) | (1 << 12) | (2 << 8) | (1 << 4) | (3 << 0);
	writel(regs, 0x105B060C);

	/* CLK_MUX_SEL_MIF1,2 */
	writel(0x01101100, 0x105B0204);
	writel(0x00000010, 0x105B0208);

	/* Wait for mux status */
	check_mux_stat(0x105B0404, 4);
	check_mux_stat(0x105B0404, 8);
	check_mux_stat(0x105B0404, 0);
	check_mux_stat(0x105B0404, 12);
	check_mux_stat(0x105B0404, 16);
	check_mux_stat(0x105B0404, 20);
	check_mux_stat(0x105B0404, 24);
	check_mux_stat(0x105B0408, 4);
	check_mux_stat(0x105B0408, 0);
	check_mux_stat(0x105B040C, 12);
	check_mux_stat(0x105B040C, 16);
	check_mux_stat(0x105B040C, 0);
	check_mux_stat(0x105B040C, 4);
	check_mux_stat(0x105B040C, 8);

	/* CLK_DIV_MIF4 */
	regs = (1 << 8) | (1 << 4) | (1 << 0);
	writel(regs, 0x105B0610);

	/* CLK_MUX_SEL_MIF0,4,5 */
	writel(0x00000001, 0x105B0214);
	writel(0x01000001, 0x105B0210);
	writel(0x00001111, 0x105B0200);

	/* Wait for mux status */
	check_mux_stat(0x105B0414, 0);
	check_mux_stat(0x105B0414, 4);
	check_mux_stat(0x105B0414, 8);
	check_mux_stat(0x105B0410, 0);
	check_mux_stat(0x105B0410, 4);
	check_mux_stat(0x105B0410, 8);
	check_mux_stat(0x105B0410, 16);
	check_mux_stat(0x105B0410, 20);
	check_mux_stat(0x105B0410, 24);
	check_mux_stat(0x105B0410, 28);
	check_mux_stat(0x105B0400, 12);
	check_mux_stat(0x105B0400, 4);
	check_mux_stat(0x105B0400, 0);
	check_mux_stat(0x105B0400, 8);

	/* BUS1 */
	/* CLK_DIV_BUS1 */
	regs = (2 << 0);
	writel(regs, 0x14800600);
	/* CLK_MUX_SEL_BUS1 */
	regs = (1 << 0);
	writel(regs, 0x14800200);
	/* Wait for mux status */
	check_mux_stat(0x14800208, 0);

	/* BUS2 */
	/* CLK_DIV_BUS2 */
	regs = (2 << 0);
	writel(regs, 0x13400600);
	/* CLK_MUX_SEL_BUS2 */
	regs = (1 << 0);
	writel(regs, 0x13400200);
	/* Wait for mux status */
	check_mux_stat(0x13400208, 0);

	/* TOP */
	/* CLK_MUX_SEL_TOP1 */
	writel(0x00000000, 0x10030204);
	/* CLK_MUX_SEL_TOP0 */
	writel(0x00000000, 0x10030200);
	/* Wait for mux status */
	check_mux_stat(0x10030404, 12);
	check_mux_stat(0x10030404, 16);
	check_mux_stat(0x10030404, 0);
	check_mux_stat(0x10030404, 4);
	check_mux_stat(0x10030404, 8);
	check_mux_stat(0x10030400, 0);
	check_mux_stat(0x10030400, 4);
	check_mux_stat(0x10030400, 8);

	/* CLK_DIV_TOP3 */
	writel(0x00441515, 0x1003060c);
	/* CLK_DIV_TOP2 */
	writel(0x00000005, 0x10030608);
	/* CLK_DIV_TOP_FSYS0 */
	writel(0x00034034, 0x1003062C);
	/* CLK_DIV_TOP_FSYS1 */
	writel(0x00000034, 0x10030630);
	/* CLK_DIV_TOP_FSYS2 */
	writel(0x0000001B, 0x10030630);
	/* CLK_DIV_TOP1 */
	writel(0x01000700, 0x10030604);
	/* CLK_DIV_TOP2 */
	writel(0x00000015, 0x10030608);
	/* CLK_DIV_TOP1 */
	writel(0x51000700, 0x10030604);
	/* CLK_DIV_TOP_PERIC2 */
	writel(0x00000333, 0x10030640);

	/* CLK_MUX_SEL_TOP_FSYS1 */
	writel(0x00000101, 0x10030224);
	/* CLK_MUX_SEL_TOP_FSYS0 */
	writel(0x01010001, 0x10030220);
	/* CLK_MUX_SEL_TOP3 */
	writel(0x00000000, 0x1003020C);
	/* Wait for mux status */
	check_mux_stat(0x1003040C, 12);
	check_mux_stat(0x10030424, 0);
	check_mux_stat(0x10030424, 8);
	check_mux_stat(0x10030420, 4);
	check_mux_stat(0x10030420, 8);
	check_mux_stat(0x10030420, 12);
	check_mux_stat(0x10030420, 16);
	check_mux_stat(0x10030420, 20);
	check_mux_stat(0x10030420, 24);
	check_mux_stat(0x10030420, 28);
	check_mux_stat(0x1003040C, 8);
	check_mux_stat(0x1003040C, 16);

	/* CLK_DIV_TOP1 */
	writel(0x51000701, 0x10030604);
	/* CLK_DIV_TOP1 */
	writel(0x51000201, 0x10030604);

	/* CLK_MUX_SEL_TOP3 */
	writel(0x00000000, 0x1003020C);
	check_mux_stat(0x1003040C, 0);
	check_mux_stat(0x1003040C, 4);

	/* CLK_MUX_SEL_TOP_PERIC0 */
	writel(0x00111000, 0x10030228);
	check_mux_stat(0x10030428, 12);
	check_mux_stat(0x10030428, 16);
	check_mux_stat(0x10030428, 20);

	/* CLK_DIV_TOP1 */
	writel(0x51111201, 0x10030604);
	/* CLK_DIV_TOP0 */
	writel(0x07107071, 0x10030600);

	/* CLK_MUX_SEL_TOP2 */
	writel(0x00000000, 0x10030208);
	check_mux_stat(0x10030408, 0);
	check_mux_stat(0x10030408, 4);

	/* CLK_DIV_TOP0 */
	writel(0x11107011, 0x10030600);
	/* CLK_MUX_SEL_TOP2 */
	writel(0x00000000, 0x10030208);
	check_mux_stat(0x10030408, 8);
	check_mux_stat(0x10030408, 12);
	/* CLK_DIV_TOP0 */
	writel(0x11107011, 0x10030600);

	/* ISP_PLL_LOCK */
	writel(0x000003E9, 0x10030000);
	/* ISP_PLL_CON0 */
	writel(0x81CC0502, 0x10030100);
	check_pll_unlock(0x10030100);

	/* CLK_MUX_SEL_TOP1 */
	writel(0x00000111, 0x10030204);
	/* CLK_MUX_SEL_TOP0 */
	writel(0x00000001, 0x10030200);
	check_mux_stat(0x10030404, 0);
	check_mux_stat(0x10030404, 4);
	check_mux_stat(0x10030404, 8);
	check_mux_stat(0x10030400, 0);
}
void system_clock_init_evt0()
{
	volatile unsigned int regs;

	writel(0x00000007, 0x14800600);
	writel(0x00000007, 0x13400600);
	writel(0x77777777, 0x10030600);
	writel(0x77777777, 0x10030604);
	writel(0x00000077, 0x10030608);
	writel(0x77777777, 0x1003061c);
	writel(0x77777777, 0x10030620);
	writel(0x77777777, 0x10030634);
	writel(0x77777777, 0x10030638);
	writel(0x77777777, 0x1003063c);
	writel(0x77777777, 0x10030644);

	/* CLK_MUX_SEL_BUS1 */
	writel(0x00000000, 0x14800200);
	/* CLK_MUX_SEL_FSYS0 */
	writel(0x00000000, 0x156E0200);
	/* CLK_MUX_SEL_FSYS1 */
	writel(0x01000000, 0x156E0204);

	clock_init_for_wakeup();

	/* EGL_CLK initialization */
	/* CLK_DIV_EGL0 */
	writel(0x00000003, 0x11800600);
	writel(0x00000000, 0x11800200);
	writel(0x00000000, 0x11800208);
	writel(0x00000001, 0x11800204);
	check_mux_stat(0x11800400, 0);
	check_mux_stat(0x11800404, 0);
	check_mux_stat(0x11800408, 0);
	check_mux_stat(0x11800408, 4);

	/* EGL_PLL_LOCK */
	writel(0x000004B1, 0x11800000);
	/* EGL_PLL_CON0 */
	regs = (1 << 31) | (350 << 16) | (6 << 8) | (1 << 0);
	writel(regs, 0x11800100);

	/* EGL_DPLL_LOCK */
	writel(0x00000259, 0x11800004);
	/* EGL_PLL_CON1 */
	regs = (1 << 31) | (100 << 16) | (3 << 8) | (2 << 0);
	writel(regs, 0x11800110);
	/* wait for pll lock */
	check_pll_unlock(0x11800100);
	check_pll_unlock(0x11800110);

	/* CLK_DIV_EGL0 */
	writel(0x00070100, 0x11800600);
	/* CLK_DIV_EGL1 */
	writel(0x00000070, 0x11800604);

	/* CLK_MUX_SEL_EGL0 */
	writel(0x00000001, 0x11800200);
	check_mux_stat(0x11800400, 0);

	/* KFC_CLK initialization */
	/* CLK_DIV_KFC0 */
	writel(0x03333103, 0x11900600);

	/* CLK_MUX_SEL_KFC0 */
	writel(0x00000000, 0x11900200);
	writel(0x00000000, 0x11900208);
	writel(0x00000001, 0x11900204);
	check_mux_stat(0x11900400, 0);
	check_mux_stat(0x11900408, 0);
	check_mux_stat(0x11900404, 0);

	/* KFC_PLL_LOCK */
	writel(0x000004B1, 0x11900000);

	/* KFC_PLL_CON0 */
	regs = (1 << 31) | (450 << 16) | (6 << 8) | (1 << 0);
	writel(regs, 0x11900100);
	check_pll_unlock(0x11900100);

	/* CLK_DIV_KFC0 */
	writel(0x03777100, 0x11900600);
	/* CLK_DIV_KFC1 */
	writel(0x00000070, 0x11900604);
	/* CLK_MUX_SEL_KFC0 */
	writel(0x00000001, 0x11900200);
	check_mux_stat(0x11900400, 0);

	/* FSYS */
	/* CLK_MUX_SEL_FSYS0 */
	writel(0x00000001, 0x156E0200);
	/* CLK_MUX_SEL_FSYS1 */
	writel(0x01111000, 0x156E0204);
	check_mux_stat(0x156E0400, 0);
	check_mux_stat(0x156E0404, 0);
	check_mux_stat(0x156E0404, 12);
	check_mux_stat(0x156E0404, 16);
	check_mux_stat(0x156E0404, 20);
	check_mux_stat(0x156E0404, 24);
}

//#define WaitForMuxChange(reg, offset)	while( ((Inp32(reg)>>(offset))&7) >=4 );

#if 0
#define blOutp32(addr, data) {cprintf("Outp32(0x%08x, 0x%08x);\n", (addr), (data)); Outp32(addr, data);} 
#define WaitUntilStatus(reg, offset, mask, stat) 	\
	{ DEBUGMSG(1, ("WaitUntilStatus(0x%08x, %d, %d, %d);\n", reg, offset, mask, stat)); while( ((Inp32(reg)>>(offset))&(mask)) == (stat) ); }
#else
#define blOutp32(addr, data) Outp32(addr, data)
#define WaitUntilStatus(reg, offset, mask, stat) 	while( ((Inp32(reg)>>(offset))&(mask)) == (stat) );
#endif
#define blSetBits(uAddr, uBaseBit, uMaskValue, uSetValue) \
    blOutp32(uAddr, (Inp32(uAddr) & ~((uMaskValue)<<(uBaseBit))) | (((uMaskValue)&(uSetValue))<<(uBaseBit)))

#ifdef EVT0
#include "cmu_evt0.c"
#else
// MUX 변경으로 수정
void InitCmuForWakeup(u32 uMphyClk) // 1066 933 800
{
	blOutp32(0x1003060C, 0x777777);


	//MIF
	blOutp32(0x105b0200, 0x00000000);
	WaitUntilStatus(0x105b0400, 12, 7, 4);
	WaitUntilStatus(0x105b0400, 4, 7, 4);
	WaitUntilStatus(0x105b0400, 0, 7, 4);
	WaitUntilStatus(0x105b0400, 8, 7, 4);

	Outp32(0x105b0004, 0x000004b1);
	Outp32(0x105b0000, 0x00000321);
	Outp32(0x105b000c, 0x00000259);
	Outp32(0x105b0008, 0x00000321);

#if 0
	Outp32(0x105b0100, 0x82150601);  // 1066
	Outp32(0x105b0110, 0x81370401); // 933
	Outp32(0x105b0120, 0x81900601); // 800
	Outp32(0x105b0130, 0x80de0401); // 667
#else
	Outp32(0x105b0100, 0x816a0401);  // 1086
	Outp32(0x105b0110, 0x81330401); // 921
	Outp32(0x105b0120, 0x81130401); // 825
	Outp32(0x105b0130, 0x80d30401); // 633
#endif
	WaitUntilStatus(0x105b0100, 29, 1, 0);
	WaitUntilStatus(0x105b0110, 29, 1, 0);
	WaitUntilStatus(0x105b0120, 29, 1, 0);
	WaitUntilStatus(0x105b0130, 29, 1, 0);

//	blOutp32(0x105b0600, 0x00002100);
//	blOutp32(0x105b0600, 0x00000000);
	blOutp32(0x105b0608, 0x00077411);
	blOutp32(0x105b0604, 0x00031100);
	blOutp32(0x105b060c, 0x00011213); // 0x10013

	if (uMphyClk == 1066)
		blOutp32(0x105b0204, 0x00000000);
	else if (uMphyClk == 933 || uMphyClk == 921)
		blOutp32(0x105b0204, 0x01001000);
	else if (uMphyClk == 667 || uMphyClk == 633)
		blOutp32(0x105b0204, 0x01111110);
	else
		blOutp32(0x105b0204, 0x01101100);

	blOutp32(0x105b0208, 0x00000101);
	blOutp32(0x105b0614, 0);

	WaitUntilStatus(0x105b0404, 4, 7, 4);
	WaitUntilStatus(0x105b0404, 8, 7, 4);
	WaitUntilStatus(0x105b0404, 0, 7, 4);
	WaitUntilStatus(0x105b0404, 12, 7, 4);
	WaitUntilStatus(0x105b0404, 16, 7, 4);
	WaitUntilStatus(0x105b0404, 20, 7, 4);
	WaitUntilStatus(0x105b0404, 24, 7, 4);
	WaitUntilStatus(0x105b0408, 4, 7, 4);
	WaitUntilStatus(0x105b0408, 0, 7, 4);
	WaitUntilStatus(0x105b040c, 12, 7, 4);
	WaitUntilStatus(0x105b040c, 16, 7, 4);
	WaitUntilStatus(0x105b040c, 0, 7, 4);
	WaitUntilStatus(0x105b040c, 4, 7, 4);
	WaitUntilStatus(0x105b040c, 8, 7, 4);

	blOutp32(0x105b0610, 0x00011111);

	blOutp32(0x105b0214, 0x00000001);
	blOutp32(0x105b0210, 0x01000001);
	blOutp32(0x105b0200, 0x00001111);
	WaitUntilStatus(0x105b0414, 0, 7, 4);
	WaitUntilStatus(0x105b0414, 4, 7, 4);
	WaitUntilStatus(0x105b0414, 8, 7, 4);
	WaitUntilStatus(0x105b0410, 0, 7, 4);
	WaitUntilStatus(0x105b0410, 4, 7, 4);
	WaitUntilStatus(0x105b0410, 8, 7, 4);
	WaitUntilStatus(0x105b0410, 16, 7, 4);
	WaitUntilStatus(0x105b0410, 20, 7, 4);
	WaitUntilStatus(0x105b0410, 24, 7, 4);
	WaitUntilStatus(0x105b0410, 28, 7, 4);
	WaitUntilStatus(0x105b0400, 12, 7, 4);
	WaitUntilStatus(0x105b0400, 4, 7, 4);
	WaitUntilStatus(0x105b0400, 0, 7, 4);
	WaitUntilStatus(0x105b0400, 8, 7, 4);

	//BUS1
	blOutp32(0x14800600, 0x00000002);

	//BUS2
	blOutp32(0x13400600, 0x00000002);
	blOutp32(0x13400200, 0x00000001);
	WaitUntilStatus(0x13400200, 0, 7, 4);

	//TOP
	blOutp32(0x1003023c, 0x00000011);
	blOutp32(0x10030204, 0x00000000);
	blOutp32(0x10030200, 0x00000000);
	WaitUntilStatus(0x10030404, 12, 7, 4);
	WaitUntilStatus(0x10030404, 16, 7, 4);
	WaitUntilStatus(0x10030404, 0, 7, 4);
	WaitUntilStatus(0x10030404, 4, 7, 4);
	WaitUntilStatus(0x10030404, 8, 7, 4);
	WaitUntilStatus(0x10030400, 4, 7, 4);
	WaitUntilStatus(0x10030400, 8, 7, 4);
	WaitUntilStatus(0x10030400, 0, 7, 4);

	blOutp32(0x10030610, 0x1); // BUS1

	blOutp32(0x1003060c, 0x00441515);
	blOutp32(0x10030644, 0x00001777);
	blOutp32(0x10030608, 0x00000005);
	blOutp32(0x1003062c, 0x00017017);
	blOutp32(0x10030630, 0x00000017);
	blOutp32(0x10030634, 0x0000001b);
	blOutp32(0x10030604, 0x01000700);
	blOutp32(0x10030608, 0x00000015);
	blOutp32(0x10030604, 0x51000700);
	blOutp32(0x10030618, 0x00000001);


	blOutp32(0x1003020c, 0x00000000);
	blOutp32(0x10030220, 0x00000001);
	blOutp32(0x10030230, 0x01010001);
	blOutp32(0x10030234, 0x00000101);

	WaitUntilStatus(0x1003040c, 12, 7, 4);
	WaitUntilStatus(0x1003040c, 8, 7, 4);
	WaitUntilStatus(0x1003040c, 16, 7, 4);

	blOutp32(0x10030604, 0x51000701);
	blOutp32(0x10030604, 0x51000201);

	blOutp32(0x1003020c, 0x00000000);
	WaitUntilStatus(0x1003040c, 0, 7, 4);
	WaitUntilStatus(0x1003040c, 4, 7, 4);

	blOutp32(0x10030604, 0x51111201);
	blOutp32(0x10030620, 0x00171717);
	blOutp32(0x10030600, 0x07107011);

	blOutp32(0x10030600, 0x11107011);
	blOutp32(0x10030208, 0x00000110);
	WaitUntilStatus(0x10030408, 0, 7, 4);
	WaitUntilStatus(0x10030408, 4, 7, 4);
	WaitUntilStatus(0x10030408, 8, 7, 4);
	WaitUntilStatus(0x10030408, 12, 7, 4);

	blOutp32(0x10030600, 0x11111011);

	blOutp32(0x10030000, 0x000003e9);
	blOutp32(0x10030100, 0x81cc0502);
	WaitUntilStatus(0x10030100, 29, 1, 0);

	blOutp32(0x10030204, 0x00001111);
	blOutp32(0x10030200, 0x00000001);
	WaitUntilStatus(0x10030404, 0, 7, 4);
	WaitUntilStatus(0x10030404, 4, 7, 4);
	WaitUntilStatus(0x10030404, 8, 7, 4);
	WaitUntilStatus(0x10030400, 0, 7, 4);
}

void InitMemClk(u32 uMemclk)
{
	blOutp32(0x105b0614, 0);
	if (uMemclk == 1066) {
		blSetBits(0x105b1000, 12, 0xFFFFF, 0x00000);
//		blOutp32(0x105b1000, 0x00000110);
		blOutp32(0x105b0208, 0x00000100);
		blOutp32(0x105b0608, 0x00055311);
		blOutp32(0x105b060c, 0x00011213);
	}
	else if (uMemclk == 933 || uMemclk == 921) {
		blSetBits(0x105b1000, 12, 0xFFFFF, 0x00100);
//		blOutp32(0x105b1000, 0x00100110);
		blOutp32(0x105b0208, 0x00000100);
		blOutp32(0x105b0608, 0x00077411);
		blOutp32(0x105b060c, 0x00011213);
	}
	else if (uMemclk == 800 || uMemclk == 825) {
		blSetBits(0x105b1000, 12, 0xFFFFF, 0x00110);
//		blOutp32(0x105b1000, 0x00110110);
		blOutp32(0x105b0208, 0x00000101);
		blOutp32(0x105b0608, 0x00089511);
		blOutp32(0x105b060c, 0x00011214);
	}
	else if (uMemclk == 667 || uMemclk == 666 || uMemclk == 633) {
		blSetBits(0x105b1000, 12, 0xFFFFF, 0x00111);
//		blOutp32(0x105b1000, 0x00111110);
		blOutp32(0x105b0208, 0x00000101);
		blOutp32(0x105b0608, 0x0008b511);
		blOutp32(0x105b060c, 0x00011214);
	}
	else if (uMemclk == 533 || uMemclk == 543) {
		blSetBits(0x105b1000, 12, 0xFFFFF, 0x10000);
//		blOutp32(0x105b1000, 0x10000110);
		blOutp32(0x105b0208, 0x00000100);
		blOutp32(0x105b0608, 0x0008b512);
		blOutp32(0x105b060c, 0x00011215);
	}
	else if (uMemclk == 400) {
		blSetBits(0x105b1000, 12, 0xFFFFF, 0x10110);
//		blOutp32(0x105b1000, 0x10110110);
		blOutp32(0x105b0208, 0x00000101);
		blOutp32(0x105b0608, 0x0008b513);
		blOutp32(0x105b060c, 0x00011217);
	}
	else if (uMemclk == 266) {
		blSetBits(0x105b1000, 12, 0xFFFFF, 0x20110);
//		blOutp32(0x105b1000, 0x20110110);
		blOutp32(0x105b0208, 0x00000101);
		blOutp32(0x105b0608, 0x000bb714);
		blOutp32(0x105b060c, 0x00011217);
	}
	else if (uMemclk == 200) {
		blSetBits(0x105b1000, 12, 0xFFFFF, 0x30110);
//		blOutp32(0x105b1000, 0x30110110);
		blOutp32(0x105b0208, 0x00000101);
		blOutp32(0x105b0608, 0x000bb714);
		blOutp32(0x105b060c, 0x00011217);
	}
	else if (uMemclk == 166) {
		blSetBits(0x105b1000, 12, 0xFFFFF, 0x40110);
//		blOutp32(0x105b1000, 0x40110110);
		blOutp32(0x105b0208, 0x00000101);
		blOutp32(0x105b0608, 0x000bb715);
		blOutp32(0x105b060c, 0x00011217);
	}
	else if (uMemclk == 133) {
		blSetBits(0x105b1000, 12, 0xFFFFF, 0x50110);
//		blOutp32(0x105b1000, 0x50110110);
		blOutp32(0x105b0208, 0x00000101);
		blOutp32(0x105b0608, 0x000bb715);
		blOutp32(0x105b060c, 0x00011217);
	}
	else if (uMemclk == 100)
	{
		blSetBits(0x105b1000, 12, 0xFFFFF, 0x70110);
//		blOutp32(0x105b1000, 0x70110110);
		blOutp32(0x105b0208, 0x00000101);
		blOutp32(0x105b0608, 0x000bb717);
		blOutp32(0x105b060c, 0x00011217);
	}
	else // 50~100Mhz for DREX Initital
	{
		blSetBits(0x105b1000, 12, 0xFFFFF, 0xf0110);
//		blOutp32(0x105b1000, 0x70110110);
		blOutp32(0x105b0208, 0x00000101);
		blOutp32(0x105b0608, 0x000bb717);
		blOutp32(0x105b060c, 0x00011217);
		blOutp32(0x105b0614, 1);
	}
}

void EnablePPROForBL(void)
{
	Outp32(0x13B80500, 0x0);
	Outp32(0x13CB0500, 0x0);
}

void EnableRCGForBL(void)
{
	Outp32(0x105e0204, 0x00000003);
	Outp32(0x105e0208, 0x00000003);
	Outp32(0x105e020c, 0x00001fff);
	Outp32(0x11050204, 0x00000003);
	Outp32(0x11050208, 0xffffffff);
	Outp32(0x1105020c, 0x00000001);
	Outp32(0x156f0204, 0x00000003);
	Outp32(0x156f0208, 0x00000007);
	Outp32(0x11460204, 0x00000001);
	Outp32(0x13b80204, 0x00000007);
	Outp32(0x13b80208, 0x0000003f);
//	Outp32(0x13b8020c, 0x00000001);
	Outp32(0x124c0204, 0x00000001);
	Outp32(0x124c0208, 0x00000001);
	Outp32(0x124c020c, 0x00000001);
	Outp32(0x13cb0204, 0x00000001);
	Outp32(0x14fa0204, 0x00000001);
	Outp32(0x152a0204, 0x00000001);
	Outp32(0x153a0204, 0x00000001);
	Outp32(0x150e0204, 0x00000001);
	Outp32(0x10fd0204, 0x00000003);
	Outp32(0x10fd0208, 0x00000003);
	Outp32(0x146f0204, 0x00000003);
	Outp32(0x146f0208, 0x00000007);
	Outp32(0x146f020c, 0x0000007f);
	Outp32(0x120f0204, 0x00000003);
	Outp32(0x120f0208, 0x00000007);
	Outp32(0x120f020c, 0x0000003f);
	Outp32(0x145f0204, 0x00000003);
	Outp32(0x145f0208, 0x00000007);
	Outp32(0x145f020c, 0x0000007f);

/*
	Outp32(0x10210200, 0x00000001);
	Outp32(0x10310200, 0x00000001);
	Outp32(0x105e0200, 0x00000037);
	Outp32(0x14830200, 0x0000001f);
	Outp32(0x13430200, 0x00000007);
	Outp32(0x11050200, 0x00000001);
	Outp32(0x14c60200, 0x00000001);
	Outp32(0x10050200, 0x00000001);
	Outp32(0x156f0200, 0x00000003);
	Outp32(0x14a90200, 0x00000003);
	Outp32(0x11460200, 0x00000003);
	Outp32(0x13b80200, 0x00000007);
	Outp32(0x124c0200, 0x00000003);
	Outp32(0x13cb0200, 0x00000007);
	Outp32(0x14fa0200, 0x00000003);
	Outp32(0x152a0200, 0x00000003);
	Outp32(0x153a0200, 0x00000003);
	Outp32(0x150e0200, 0x00000003);
	Outp32(0x10fd0200, 0x0000000f);
	Outp32(0x146f0200, 0x00000001);
	Outp32(0x120f0200, 0x00000003);
	Outp32(0x145f0200, 0x00000003);
*/

}

void InitCmuForBl(int initial, u32 uEglClkMhz, u32 uKfcClkMhz, u32 uMphyClk)
{
	volatile u32 i;

//	blOutp32(0x120f031c, 0x13); // cam0
//	blOutp32(0x145F031c, 0x13); // cam1
//	blOutp32(0x146f031c, 0x13); // isp
//	blOutp32(0x14fa031c, 0x13); // hevc

	blOutp32(0x10030308, 0x11111111);
	blOutp32(0x1003030c, 0x11111);
	for (i=0; i<1000000; i++);

	if (initial==1)
	{

		blOutp32(0x14800600, 0x7);
		blOutp32(0x13400600, 0x7);
		blOutp32(0x12460600, 0x7);
		blOutp32(0x150D0600, 0x7);
		blOutp32(0x14AA0600, 0x777 );
		blOutp32(0x15280600, 0x7 );
		blOutp32(0x15380600, 0x7 );
		blOutp32(0x14F80600, 0x7 );
		blOutp32(0x10030600, 0x77777777);
		blOutp32(0x10030604, 0x77777777);
		blOutp32(0x10030608, 0x77);
		blOutp32(0x10030618, 0x7);
		blOutp32(0x1003061C, 0x77777777);
		blOutp32(0x10030620, 0x77777777);
		blOutp32(0x10030634, 0x77777777);
		blOutp32(0x10030638, 0x00019777);
		blOutp32(0x1003063C, 0x77777777);
		blOutp32(0x10030644, 0x77777777);

		blOutp32(0x13b90200, 0x00000000);
		blOutp32(0x13b9020c, 0x00000000);
		blOutp32(0x13b90204, 0x00000000);
		blOutp32(0x156e0200, 0x00000000);
		// For ufs, 24th bit should be 1.
		blOutp32(0x156e0204, 0x01000000);
		blOutp32(0x13cf0200, 0x00000000);
		blOutp32(0x150d0200, 0x00000000);
		blOutp32(0x12460200, 0x00000000);
		blOutp32(0x14f80200, 0x00000000);
		blOutp32(0x15380200, 0x00000000);
		blOutp32(0x146d0200, 0x00000000);
		blOutp32(0x120d0200, 0x00000000);
		blOutp32(0x145d0200, 0x00000000);

//		EnablePPROForBL();
		EnableRCGForBL();
	}

	InitCmuForWakeup(uMphyClk);

	if (initial==1)
	{
		//EGL
#if 1
		blOutp32(0x11800600, 0x00000003);
		blOutp32(0x11800200, 0x00000000);
		blOutp32(0x11800208, 0x00000000);
		blOutp32(0x11800208, 0x00000000);
		blOutp32(0x11800204, 0x00000001);
		WaitUntilStatus(0x11800400, 0, 7, 4);
		WaitUntilStatus(0x11800408, 0, 7, 4);
		WaitUntilStatus(0x11800404, 0, 7, 4);

		blOutp32(0x11800000, 0x000004b1);
		if (uEglClkMhz <= 500)
			blOutp32(0x11800100, 0x80000602|uEglClkMhz<<16);
		else if (uKfcClkMhz <= 1000)
			blOutp32(0x11800100, 0x80000601|(uEglClkMhz/2)<<16);
		else
			blOutp32(0x11800100, 0x80000600|(uEglClkMhz/4)<<16);
		WaitUntilStatus(0x11800100, 29, 1, 0);

		blOutp32(0x11800600, 0x00777200);
		blOutp32(0x11800604, 0x00000071);

		blOutp32(0x11800200, 0x00000001);
		WaitUntilStatus(0x11800400, 0, 7, 4);
#endif
		//KFC
		blOutp32(0x11900600, 0x03333103);

		blOutp32(0x11900200, 0x00000000);
		blOutp32(0x11900208, 0x00000000);
		blOutp32(0x11900204, 0x00000001);
		WaitUntilStatus(0x11900400, 0, 7, 4);
		WaitUntilStatus(0x11900408, 0, 7, 4);
		WaitUntilStatus(0x11900404, 0, 7, 4);

		blOutp32(0x11900000, 0x000004b1);
		if (uKfcClkMhz <= 500)
			blOutp32(0x11900100, 0x80000602|uKfcClkMhz<<16);
		else if (uKfcClkMhz <= 1000)
			blOutp32(0x11900100, 0x80000601|(uKfcClkMhz/2)<<16);
		else
			blOutp32(0x11900100, 0x80000600|(uKfcClkMhz/4)<<16);

		WaitUntilStatus(0x11900100, 29, 1, 0);

		blOutp32(0x11900600, 0x03777100);
		blOutp32(0x11900604, 0x00000071);

		blOutp32(0x11900200, 0x00000001);
		WaitUntilStatus(0x11900400, 0, 7, 4);

		//AUD
		blOutp32(0x10030200, 0x00000001);
		blOutp32(0x10030200, 0x00000001);
		blOutp32(0x114c0200, 0x00000000);
		WaitUntilStatus(0x10030400, 8, 7, 4);
		WaitUntilStatus(0x10030400, 4, 7, 4);
		WaitUntilStatus(0x114c0400, 8, 7, 4);

		blOutp32(0x10030004, 0x00002329);
		blOutp32(0x10030114, 0x00000000);
		blOutp32(0x10030110, 0x80c50303);
		WaitUntilStatus(0x10030110, 29, 1, 0);

		blOutp32(0x114c0600, 0x00000520);
		blOutp32(0x114c0604, 0x000715f3);

		blOutp32(0x10030200, 0x00000111);
		blOutp32(0x114c0200, 0x00000011);
		WaitUntilStatus(0x10030400, 8, 7, 4);
		WaitUntilStatus(0x10030400, 4, 7, 4);
		WaitUntilStatus(0x114c0400, 4, 7, 4);
		WaitUntilStatus(0x114c0400, 0, 7, 4);

		//G3D
		blOutp32(0x14aa0200, 0x00000000);
		WaitUntilStatus(0x14aa0400, 0, 7, 4);

		blOutp32(0x14aa0000, 0x000004b1);
		blOutp32(0x14aa0100, 0x810a0602);
		WaitUntilStatus(0x14aa0100, 29, 1, 0);
		blOutp32(0x14aa0600, 0x00000030);

		blOutp32(0x14aa0200, 0x00000001);
		WaitUntilStatus(0x14aa0400, 0, 7, 4);

		//FSYS
		blOutp32(0x156e0200, 0x00000001);
		// For ufs, 24th bit should be 1.
		blOutp32(0x156e0204, 0x01111000);
		WaitUntilStatus(0x156e0404, 16, 7, 4);
		WaitUntilStatus(0x156e0404, 12, 7, 4);
		WaitUntilStatus(0x156e0404, 24, 7, 4);
		WaitUntilStatus(0x156e0400, 0, 7, 4);
		WaitUntilStatus(0x156e0404, 0, 7, 4);
		WaitUntilStatus(0x156e0404, 20, 7, 4);

		//G2D
		blOutp32(0x12460600, 0x00000001);
		blOutp32(0x12460200, 0x00000011);
		WaitUntilStatus(0x12460400, 0, 7, 4);
		WaitUntilStatus(0x12460400, 4, 7, 4);

		//GSCL
		blOutp32(0x150d0600, 0x00000003);
		blOutp32(0x13cf0200, 0x00000011);
		WaitUntilStatus(0x13cf0400, 0, 7, 4);
		WaitUntilStatus(0x13cf0400, 4, 7, 4);

		//MSCL
		blOutp32(0x150d0600, 0x00000001);
		blOutp32(0x150d0200, 0x00000011);
		WaitUntilStatus(0x150d0400, 4, 7, 4);
		WaitUntilStatus(0x150d0400, 0, 7, 4);

		//HEVC
		blOutp32(0x14f80600, 0x00000003);
		blOutp32(0x14f80200, 0x00000001);
		WaitUntilStatus(0x14f80400, 0, 7, 4);


		//MFC0
		blOutp32(0x15280600, 0x00000003);
		blOutp32(0x15280200, 0x00000001);
		WaitUntilStatus(0x15280400, 0, 7, 4);

		//MFC1
		blOutp32(0x15380600, 0x00000003);
		blOutp32(0x15380200, 0x00000001);
		WaitUntilStatus(0x15380400, 0, 7, 4);
		//ISP
		blOutp32(0x146d0200, 0x00000000);
		blOutp32(0x146d0200, 0x00000000);
		WaitUntilStatus(0x146d0400, 0, 7, 4);
		WaitUntilStatus(0x146d0400, 4, 7, 4);

		blOutp32(0x146d0600, 0x00001411);
		blOutp32(0x146d0200, 0x00000001);
		blOutp32(0x146d0200, 0x00000011);
		WaitUntilStatus(0x146d0400, 0, 7, 4);
		WaitUntilStatus(0x146d0400, 4, 7, 4);

		//CAM1
		blOutp32(0x145d0200, 0x00000000);
		WaitUntilStatus(0x145d0400, 0, 7, 4);

		blOutp32(0x145d0600, 0x00003131);
		blOutp32(0x145d0604, 0x00001010);

		blOutp32(0x145d0208, 0x00110111);
		blOutp32(0x145d0200, 0x00000111);
		WaitUntilStatus(0x145d0408, 0, 7, 4);
		WaitUntilStatus(0x145d0408, 4, 7, 4);
		WaitUntilStatus(0x145d0408, 8, 7, 4);
		WaitUntilStatus(0x145d0408, 12, 7, 4);
		WaitUntilStatus(0x145d0408, 16, 7, 4);
		WaitUntilStatus(0x145d0408, 20, 7, 4);
		WaitUntilStatus(0x145d0400, 0, 7, 4);
		WaitUntilStatus(0x145d0400, 4, 7, 4);
		WaitUntilStatus(0x145d0400, 8, 7, 4);

		//CAM0
		blOutp32(0x120d0200, 0x00000000);
		WaitUntilStatus(0x120d0400, 0, 7, 4);
		WaitUntilStatus(0x120d0400, 4, 7, 4);
		WaitUntilStatus(0x120d0400, 8, 7, 4);

		blOutp32(0x120d0600, 0x00000310);
		blOutp32(0x120d0604, 0x00101010);
		blOutp32(0x120d0608, 0x00001010);
		blOutp32(0x120d060c, 0x00000010);

		blOutp32(0x120d0208, 0x00000000);
		blOutp32(0x120d020c, 0x00000000);
		blOutp32(0x120d0210, 0x00001000);
		WaitUntilStatus(0x120d0408, 4, 7, 4);
		WaitUntilStatus(0x120d0408, 12, 7, 4);
		WaitUntilStatus(0x120d0408, 20, 7, 4);
		WaitUntilStatus(0x120d0408, 8, 7, 4);
		WaitUntilStatus(0x120d0408, 16, 7, 4);
		WaitUntilStatus(0x120d0408, 24, 7, 4);
		WaitUntilStatus(0x120d0410, 8, 7, 4);
		WaitUntilStatus(0x120d0410, 12, 7, 4);
		WaitUntilStatus(0x120d0410, 4, 7, 4);
		WaitUntilStatus(0x120d0410, 0, 7, 4);
		WaitUntilStatus(0x120d0408, 0, 7, 4);

		blOutp32(0x120d0200, 0x00000111);
		WaitUntilStatus(0x120d0400, 0, 7, 4);
		WaitUntilStatus(0x120d0400, 4, 7, 4);
		WaitUntilStatus(0x120d0400, 8, 7, 4);

		//DISP
		blOutp32(0x13b90200, 0x00000000);
		blOutp32(0x13b90204, 0x00000000);
		blOutp32(0x13b9020c, 0x00000000);

		blOutp32(0x13b90600, 0x00000002);

		blOutp32(0x13b9020c, 0x00001111);
		blOutp32(0x13b90204, 0x00011111);
		WaitUntilStatus(0x13b90400, 0, 7, 4);
		WaitUntilStatus(0x13b9040c, 0, 7, 4);
		WaitUntilStatus(0x13b9040c, 4, 7, 4);
		WaitUntilStatus(0x13b90404, 16, 7, 4);
		WaitUntilStatus(0x13b90404, 4, 7, 4);
		WaitUntilStatus(0x13b90404, 8, 7, 4);
		WaitUntilStatus(0x13b90404, 0, 7, 4);
		WaitUntilStatus(0x13b90404, 12, 7, 4);
		WaitUntilStatus(0x13b9040c, 0, 7, 4);
		WaitUntilStatus(0x13b9040c, 4, 7, 4);
		WaitUntilStatus(0x13b90404, 16, 7, 4);

		blOutp32(0x13b90000, 0x000003e9);
		blOutp32(0x13b90100, 0x81f40502);
		WaitUntilStatus(0x13b90100, 29, 1, 0);
		blOutp32(0x13b90200, 0x00000001);
		WaitUntilStatus(0x13b90400, 0, 7, 4);

		//CPIF
		blOutp32(0x10fc0200, 0x00000000);
		blOutp32(0x10fc0208, 0x00000000);
		WaitUntilStatus(0x10fc0400, 0, 7, 4);
		WaitUntilStatus(0x10fc0408, 0, 7, 4);
		blOutp32(0x10fc0600, 0x00000016);

		blOutp32(0x10fc0000, 0x000004b1);
		blOutp32(0x10fc0100, 0x82560602);
		WaitUntilStatus(0x10fc0100, 29, 1, 0);
		blOutp32(0x10fc0200, 0x00000001);
		WaitUntilStatus(0x10fc0400, 0, 7, 4);

	}

//	OpenConsole();
}
#endif

void system_clock_init (void)
{
	unsigned int rev_num = (readl(EXYNOS5_PRO_ID) & 0x000000F0) >> 4;

	if (rev_num == 1)
		InitCmuForBl(1, 800, 800, 800);
	else
		system_clock_init_evt0();
}
