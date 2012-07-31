/*
 * (C) Copyright 2011 Samsung Electronics Co. Ltd
 *
 * See file CREDITS for list of people who contributed to this
 * project.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 */

#ifndef _VAL_SMDK5410_H
#define _VAL_SMDK5410_H

#include <config.h>
#include <version.h>

#include <asm/arch/cpu.h>


/*******************************************************************************
 * PLL LOCK
 ******************************************************************************/
#define APLL_LOCK_VAL		(0x320)
#define MPLL_LOCK_VAL		(0x258)
#define BPLL_LOCK_VAL		(0x258)
#define KPLL_LOCK_VAL		(0x258)
#ifdef CONFIG_CPU_EXYNOS5410_EVT0
#define EPLL_LOCK_VAL		(0x1770)
#else
#define EPLL_LOCK_VAL		(0x2328)
#endif


/*******************************************************************************
 * SRC
 ******************************************************************************/
#define CLK_SRC_CORE0_VAL	(0x00060000)
#define CLK_SRC_CORE1_VAL	(0x0)
#define CLK_SRC_TOP0_VAL	(0x00000000)
#define CLK_SRC_TOP1_VAL	(0x00000000)
#define CLK_SRC_TOP2_VAL	(0x01100000)
#define CLK_SRC_FSYS_VAL	(0x30000666)
#define CLKDIV4_RATIO_VAL	(0x00000313)
#define CLK_SRC_CDREX_VAL	(0x00001000)


/*******************************************************************************
 * DIV
 ******************************************************************************/
/* DIV CPU0 VAL	*/
#ifdef CONFIG_CPU_EXYNOS5410_EVT0
#if defined(CONFIG_CLK_ARM_1200)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x2
#define PCLK_DBG_RATIO			0x1
#define ATB_RATIO			0x5
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x2
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_1000)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x1
#define PCLK_DBG_RATIO			0x1
#define ATB_RATIO			0x4
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x2
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_800)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x1
#define PCLK_DBG_RATIO			0x1
#define ATB_RATIO			0x3
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x1
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_600)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x1
#define ATB_RATIO			0x2
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x1
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_533)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x0
#define ATB_RATIO			0x3
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x1
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_400)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x1
#define ATB_RATIO			0x1
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x1
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_333)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x0
#define ATB_RATIO			0x3
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x1
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_300)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x1
#define ATB_RATIO			0x1
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x1
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_200)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x1
#define ATB_RATIO			0x0
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x0
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_100)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x1
#define ATB_RATIO			0x0
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x0
#define ARM_RATIO			0x0
#endif
#else	/* CONFIG_CPU_EXYNOS5410_EVT1 */
#if defined(CONFIG_CLK_ARM_1200)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x3
#define PCLK_DBG_RATIO			0x4
#define ATB_RATIO			0x6
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x3
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_1100)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x2
#define PCLK_DBG_RATIO			0x4
#define ATB_RATIO			0x6
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x3
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_1000)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x2
#define PCLK_DBG_RATIO			0x4
#define ATB_RATIO			0x6
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x3
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_900)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x2
#define PCLK_DBG_RATIO			0x3
#define ATB_RATIO			0x6
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x3
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_800)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x1
#define PCLK_DBG_RATIO			0x3
#define ATB_RATIO			0x4
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x2
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_600)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x2
#define ATB_RATIO			0x4
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x2
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_533)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x2
#define ATB_RATIO			0x3
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x1
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_400)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x1
#define ATB_RATIO			0x3
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x1
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_333)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x1
#define ATB_RATIO			0x3
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x1
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_300)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x1
#define ATB_RATIO			0x3
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x1
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_200)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x1
#define ATB_RATIO			0x3
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x1
#define ARM_RATIO			0x0
#elif defined(CONFIG_CLK_ARM_100)
#define ARM2_RATIO			0x0
#define APLL_RATIO			0x0
#define PCLK_DBG_RATIO			0x1
#define ATB_RATIO			0x3
#define ACP_RATIO			0x0
#define CPUD_RATIO			0x1
#define ARM_RATIO			0x0
#endif
#endif

#define CLK_DIV_CPU0_VAL	((ARM2_RATIO << 28)		\
				| (APLL_RATIO << 24)		\
				| (PCLK_DBG_RATIO << 20)	\
				| (ATB_RATIO << 16)		\
				| (ACP_RATIO << 8)		\
				| (CPUD_RATIO << 4)		\
				| (ARM_RATIO))


/* DIV KFC VAL	*/
#if defined(CONFIG_CLK_KFC_1200)
#define KPLL_RATIO			0x3
#define PCLK_RATIO			0x3
#define HPM_RATIO			0x1
#define ACLK_RATIO			0x2
#define KFC_RATIO			0x0
#elif defined(CONFIG_CLK_KFC_1000)
#define KPLL_RATIO			0x3
#define PCLK_RATIO			0x3
#define HPM_RATIO			0x1
#define ACLK_RATIO			0x2
#define KFC_RATIO			0x0
#elif defined(CONFIG_CLK_KFC_800)
#define KPLL_RATIO			0x3
#define PCLK_RATIO			0x3
#define HPM_RATIO			0x1
#define ACLK_RATIO			0x1
#define KFC_RATIO			0x0
#elif defined(CONFIG_CLK_KFC_600)
#define KPLL_RATIO			0x3
#define PCLK_RATIO			0x3
#ifdef CONFIG_CPU_EXYNOS5410_EVT0
#define HPM_RATIO			0x0
#else /* CONFIG_CPU_EXYNOS5410_EVT1 */
#define HPM_RATIO			0x1
#endif
#define ACLK_RATIO			0x1
#define KFC_RATIO			0x0
#elif defined(CONFIG_CLK_KFC_432)
#define KPLL_RATIO			0x3
#define PCLK_RATIO			0x3
#ifdef CONFIG_CPU_EXYNOS5410_EVT0
#define HPM_RATIO			0x0
#else /* CONFIG_CPU_EXYNOS5410_EVT1 */
#define HPM_RATIO			0x1
#endif
#define ACLK_RATIO			0x1
#define KFC_RATIO			0x0
#elif defined(CONFIG_CLK_KFC_400)
#define KPLL_RATIO			0x3
#define PCLK_RATIO			0x3
#define HPM_RATIO			0x1
#define ACLK_RATIO			0x1
#define KFC_RATIO			0x0
#elif defined(CONFIG_CLK_KFC_350)
#define KPLL_RATIO			0x3
#define PCLK_RATIO			0x3
#define HPM_RATIO			0x1
#define ACLK_RATIO			0x1
#define KFC_RATIO			0x0
#elif defined(CONFIG_CLK_KFC_330)
#define KPLL_RATIO			0x3
#define PCLK_RATIO			0x3
#define HPM_RATIO			0x1
#define ACLK_RATIO			0x1
#define KFC_RATIO			0x0
#elif defined(CONFIG_CLK_KFC_300)
#define KPLL_RATIO			0x3
#define PCLK_RATIO			0x3
#ifdef CONFIG_CPU_EXYNOS5410_EVT0
#define HPM_RATIO			0x0
#else /* CONFIG_CPU_EXYNOS5410_EVT1 */
#define HPM_RATIO			0x1
#endif
#define ACLK_RATIO			0x1
#define KFC_RATIO			0x0
#elif defined(CONFIG_CLK_KFC_200)
#ifdef CONFIG_CPU_EXYNOS5410_EVT0
#define KPLL_RATIO			0x0
#define PCLK_RATIO			0x1
#define HPM_RATIO			0x0
#define ACLK_RATIO			0x0
#define KFC_RATIO			0x0
#else /* CONFIG_CPU_EXYNOS5410_EVT1 */
#define KPLL_RATIO			0x3
#define PCLK_RATIO			0x3
#define HPM_RATIO			0x1
#define ACLK_RATIO			0x1
#define KFC_RATIO			0x0
#endif
#elif defined(CONFIG_CLK_KFC_100)
#ifdef CONFIG_CPU_EXYNOS5410_EVT0
#define KPLL_RATIO			0x0
#define PCLK_RATIO			0x0
#define HPM_RATIO			0x0
#define ACLK_RATIO			0x0
#define KFC_RATIO			0x0
#else /* CONFIG_CPU_EXYNOS5410_EVT1 */
#define KPLL_RATIO			0x3
#define PCLK_RATIO			0x3
#define HPM_RATIO			0x1
#define ACLK_RATIO			0x1
#define KFC_RATIO			0x0
#endif
#endif

#define CLK_DIV_KFC0_VAL	((KPLL_RATIO << 24)	\
				| (PCLK_RATIO << 20)	\
				| (HPM_RATIO << 8)	\
				| (ACLK_RATIO << 4)	\
				| (KFC_RATIO))


#define CLK_DIV_CORE1_VAL	(0x00000F00)
#define CLK_DIV_TOP0_VAL	(0x01113303)
#define CLK_DIV_TOP1_VAL	(0x31100000)
#define CLK_DIV_FSYS0_VAL	(0x0)
#ifdef CONFIG_CPU_EXYNOS5410_EVT0
#define CLK_DIV_FSYS1_VAL	(0x0)
#define CLK_DIV_FSYS2_VAL	(0x0)
#else
#define CLK_DIV_FSYS1_VAL	(0x000F000F)
#define CLK_DIV_FSYS2_VAL	(0x0000000F)
#endif
#define CLK_DIV_CDREX0_VAL	(0x31010100)
#define CLK_DIV_CDREX1_VAL	(0x00000011)


/*******************************************************************************
 * PLL CON
 ******************************************************************************/
/* APLL	*/
#if defined(CONFIG_CLK_ARM_1200)
#define APLL_MDIV			0xC8
#define APLL_PDIV			0x2
#define APLL_SDIV			0x1
#elif defined(CONFIG_CLK_ARM_1100)
#define APLL_MDIV			0x113
#define APLL_PDIV			0x6
#define APLL_SDIV			0x0
#elif defined(CONFIG_CLK_ARM_1000)
#define APLL_MDIV			0xFA
#define APLL_PDIV			0x3
#define APLL_SDIV			0x1
#elif defined(CONFIG_CLK_ARM_900)
#define APLL_MDIV			0x96
#define APLL_PDIV			0x2
#define APLL_SDIV			0x1
#elif defined(CONFIG_CLK_ARM_800)
#define APLL_MDIV			0xC8
#define APLL_PDIV			0x3
#define APLL_SDIV			0x1
#elif defined(CONFIG_CLK_ARM_600)
#define APLL_MDIV			0xC8
#define APLL_PDIV			0x2
#define APLL_SDIV			0x2
#elif defined(CONFIG_CLK_ARM_533)
#define APLL_MDIV			0x10A
#define APLL_PDIV			0x3
#define APLL_SDIV			0x2
#elif defined(CONFIG_CLK_ARM_400)
#define APLL_MDIV			0xC8
#define APLL_PDIV			0x3
#define APLL_SDIV			0x2
#elif defined(CONFIG_CLK_ARM_333)
#define APLL_MDIV			0xDE
#define APLL_PDIV			0x4
#define APLL_SDIV			0x2
#elif defined(CONFIG_CLK_ARM_300)
#define APLL_MDIV			0x190
#define APLL_PDIV			0x4
#define APLL_SDIV			0x3
#elif defined(CONFIG_CLK_ARM_200)
#define APLL_MDIV			0xC8
#define APLL_PDIV			0x3
#define APLL_SDIV			0x3
#elif defined(CONFIG_CLK_ARM_100)
#define APLL_MDIV			0xC8
#define APLL_PDIV			0x3
#define APLL_SDIV			0x4
#endif

/* KPLL CON VAL	*/
#if defined(CONFIG_CLK_KFC_1200)
#define KPLL_MDIV			0xC8
#define KPLL_PDIV			0x2
#define KPLL_SDIV			0x1
#elif defined(CONFIG_CLK_KFC_1000)
#define KPLL_MDIV			0xFA
#define KPLL_PDIV			0x3
#define KPLL_SDIV			0x1
#elif defined(CONFIG_CLK_KFC_800)
#define KPLL_MDIV			0xC8
#define KPLL_PDIV			0x3
#define KPLL_SDIV			0x1
#elif defined(CONFIG_CLK_KFC_600)
#define KPLL_MDIV			0xC8
#define KPLL_PDIV			0x2
#define KPLL_SDIV			0x2
#elif defined(CONFIG_CLK_KFC_432)
#define KPLL_MDIV			0x120
#define KPLL_PDIV			0x4
#define KPLL_SDIV			0x2
#elif defined(CONFIG_CLK_KFC_400)
#define KPLL_MDIV			0xC8
#define KPLL_PDIV			0x3
#define KPLL_SDIV			0x2
#elif defined(CONFIG_CLK_KFC_350)
#define KPLL_MDIV			0xAF
#define KPLL_PDIV			0x3
#define KPLL_SDIV			0x2
#elif defined(CONFIG_CLK_KFC_330)
#define KPLL_MDIV			0x6E
#define KPLL_PDIV			0x2
#define KPLL_SDIV			0x2
#elif defined(CONFIG_CLK_KFC_300)
#define KPLL_MDIV			0x190
#define KPLL_PDIV			0x4
#define KPLL_SDIV			0x3
#elif defined(CONFIG_CLK_KFC_200)
#define KPLL_MDIV			0xC8
#define KPLL_PDIV			0x3
#define KPLL_SDIV			0x3
#elif defined(CONFIG_CLK_KFC_100)
#define KPLL_MDIV			0xC8
#define KPLL_PDIV			0x3
#define KPLL_SDIV			0x4
#endif

/* CON0 VAL */
#define set_pll(mdiv, pdiv, sdiv) (1<<31 | mdiv<<16 | pdiv<<8 | sdiv)

#define APLL_CON0_VAL	set_pll(APLL_MDIV, APLL_PDIV, APLL_SDIV)
#define KPLL_CON0_VAL	set_pll(KPLL_MDIV, KPLL_PDIV, KPLL_SDIV)

#define BPLL_CON0_VAL		(0x80C80301)
#define CPLL_CON0_VAL		(0x80DE0401)
#define DPLL_CON0_VAL		(0x80C80202)
#define EPLL_CON0_VAL		(0x80C80303)
#define IPLL_CON0_VAL		(0x80DE0401)
#define MPLL_CON0_VAL		(0x80C80301)
#define VPLL_CON0_VAL		(0x81C30B03)

/* CON1 VAL	*/
#define APLL_CON1_VAL		(0x0020F300)
#define BPLL_CON1_VAL		(0x0020F300)
#define CPLL_CON1_VAL		(0x0020F300)
#define DPLL_CON1_VAL		(0x0020F300)
#define EPLL_CON1_VAL		(0x0)
#define IPLL_CON1_VAL		(0x0020F300)
#define KPLL_CON1_VAL		(0x00200000)
#define MPLL_CON1_VAL		(0x0020F300)
#define VPLL_CON1_VAL		(0x3850)

/* CON2 VAL */
#define EPLL_CON2_VAL		(0x00000080)
#define VPLL_CON2_VAL		(0x00000080)







#define UART_UBRDIV_VAL	0x6C    /* (SCLK_UART/(115200*16) -1) */
#define UART_UDIVSLOT_VAL 0x8   /*((((SCLK_UART*10/(115200*16) -10))%10)*16/10)*/


/*******************************************************************************
 * End of smdk5410_val.h
 ******************************************************************************/
#endif
