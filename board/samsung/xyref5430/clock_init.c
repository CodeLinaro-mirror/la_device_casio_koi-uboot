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
	writel(0x000004B1, 0x105B0000);
	writel(0x00000259, 0x105B000C);
	writel(0x00000321, 0x105B0008);
	/* MEM_PLL_CON0 */
	regs = (1 << 31) | (400 << 16) | (6 << 8) | (1 << 0);
	writel(regs, 0x105B0110);
	/* BUS_PLL_CON0 */
	regs = (1 << 31) | (400 << 16) | (6 << 8) | (1 << 0);
	writel(regs, 0x105B0100);
	/* BUS_DPLL_CON0 */
	regs = (1 << 31) | (100 << 16) | (3 << 8) | (0 << 0);
	writel(regs, 0x105B0130);
	/* MFC_PLL_CON0 */
	regs = (1 << 31) | (222 << 16) | (4 << 8) | (0 << 0);
	writel(regs, 0x105B0120);
	check_pll_unlock(0x105B0100);
	check_pll_unlock(0x105B0110);
	check_pll_unlock(0x105B0120);
	check_pll_unlock(0x105B0130);

	/* CLK_DIV_MIF0,1,2,3 */
	regs = (2 << 12) | (1 << 8) | (0 << 4) | (0 << 0);
	writel(regs, 0x105B0600);
	regs = (5 << 16) | (5 << 12) | (3 << 8) | (1 << 4) | (1 << 0);
	writel(regs, 0x105B0608);
	regs = (3 << 16) | (1 << 12) | (1 << 8) | (0 << 4) | (0 << 0);
	writel(regs, 0x105B0604);
	regs = (1 << 16) | (1 << 12) | (2 << 8) | (1 << 4) | (3 << 0);
	writel(regs, 0x105B060C);

	/* CLK_MUX_SEL_MIF1,2 */
	writel(0x00000000, 0x105B0208);
	writel(0x01000000, 0x105B0204);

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

	/* CLK_MUX_SEL_TOP_PERIC0 */
	writel(0x00111000, 0x10030228);
	check_mux_stat(0x10030428, 12);
	check_mux_stat(0x10030428, 16);
	check_mux_stat(0x10030428, 20);

	/* CLK_DIV_TOP1 */
	writel(0x51000701, 0x10030604);
	writel(0x51000201, 0x10030604);

	/* CLK_MUX_SEL_TOP3 */
	writel(0x00000000, 0x1003020C);
	check_mux_stat(0x1003040C, 0);
	check_mux_stat(0x1003040C, 4);

	/* CLK_DIV_TOP1 */
	writel(0x51111201, 0x10030604);
	/* CLK_DIV_TOP0 */
	writel(0x07007011, 0x10030600);
	/* CLK_MUX_SEL_TOP2 */
	writel(0x00000010, 0x10030208);
	check_mux_stat(0x10030408, 0);
	check_mux_stat(0x10030408, 4);
	/* CLK_DIV_TOP0 */
	writel(0x11107011, 0x10030600);
	/* CLK_MUX_SEL_TOP2 */
	writel(0x00000110, 0x10030208);
	check_mux_stat(0x10030408, 8);
	check_mux_stat(0x10030408, 12);
	/* CLK_DIV_TOP0 */
	writel(0x11111011, 0x10030600);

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
void system_clock_init()
{
	volatile unsigned int regs;

	writel(0x00000007, 0x14800600);
	writel(0x00000007, 0x13400600);
	writel(0x00000007, 0x12460600);
	writel(0x00000007, 0x150D0600);
	writel(0x00000777, 0x14AA0600);
	writel(0x00000007, 0x15280600);
	writel(0x00000007, 0x15380600);
	writel(0x00000007, 0x14F80600);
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
	writel(0x00050100, 0x11800600);
	/* CLK_DIV_EGL1 */
	writel(0x00000071, 0x11800604);

	/* CLK_MUX_SEL_EGL0 */
	writel(0x00000001, 0x11800200);
	check_mux_stat(0x11800400, 0);

	/* KFC_CLK initialization */
	/* CLK_DIV_KFC0 */
	writel(0x03333103, 0x11900600);

	/* CLK_MUX_SEL_KFC0 */
	writel(0x00000000, 0x11900200);
	check_mux_stat(0x11900400, 0);

	/* KFC_PLL_LOCK */
	writel(0x000004B1, 0x11900000);

	/* KFC_PLL_CON0 */
	regs = (1 << 31) | (450 << 16) | (6 << 8) | (1 << 0);
	writel(regs, 0x11900100);
	check_pll_unlock(0x11900100);

	/* CLK_DIV_KFC0 */
	writel(0x02777100, 0x11900600);
	/* CLK_DIV_KFC1 */
	writel(0x00000071, 0x11900604);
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
