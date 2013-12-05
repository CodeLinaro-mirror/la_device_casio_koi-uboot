/*
 * (C) Copyright 2013 Samsung Electronics Co. Ltd
 *
 * See file CREDITS for list of people who contributed to this
 * project.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 */

#ifndef __PMIC_H__
#define __PMIC_H__

#define GPD1CON		*(volatile unsigned long *)(0x114000C0)
#define GPD1DAT		*(volatile unsigned long *)(0x114000C4)
#define GPD1PUD		*(volatile unsigned long *)(0x114000C8)

#define IIC0_ESCL_Hi	GPD1DAT |= (0x1<<1)
#define IIC0_ESCL_Lo	GPD1DAT &= ~(0x1<<1)
#define IIC0_ESDA_Hi	GPD1DAT |= (0x1<<0)
#define IIC0_ESDA_Lo	GPD1DAT &= ~(0x1<<0)

#define IIC1_ESCL_Hi	GPD1DAT |= (0x1<<3)
#define IIC1_ESCL_Lo	GPD1DAT &= ~(0x1<<3)
#define IIC1_ESDA_Hi	GPD1DAT |= (0x1<<2)
#define IIC1_ESDA_Lo	GPD1DAT &= ~(0x1<<2)

#define IIC0_ESCL_INP	GPD1CON &= ~(0xf<<4)
#define IIC0_ESCL_OUTP	GPD1CON = (GPD1CON & ~(0xf<<4))|(0x1<<4)

#define IIC0_ESDA_INP	GPD1CON &= ~(0xf<<0)
#define IIC0_ESDA_OUTP	GPD1CON = (GPD1CON & ~(0xf<<0))|(0x1<<0)

#define DELAY		100

/* S2MPS14 slave address */
#define S2MPS14_WR_ADDR	0xCC
#define S2MPS14_RD_ADDR	0xCD

#define VDD_BASE_VOLT_BUCK1	65000
#define VDD_VOLT_STEP_BUCK1	625
#define MIN_VOLT_BUCK1	650
#define MAX_RD_VAL_BUCK1	0xFC
#define RD_BUCK_VOLT_BUCK1(x)	(((x > MAX_RD_VAL_BUCK1) ? 0 : \
			((x * VDD_VOLT_STEP_BUCK1) + VDD_BASE_VOLT_BUCK1) / 100))
#define WR_BUCK_VOLT_BUCK1(x)	((x < MIN_VOLT_BUCK1) ? 0 : \
			((((x) * 100) - VDD_BASE_VOLT_BUCK1) / VDD_VOLT_STEP_BUCK1))

#define VDD_BASE_VOLT	60000
#define VDD_VOLT_STEP	625
#define MIN_VOLT	600
#define MAX_RD_VAL	0xA0
#define RD_BUCK_VOLT(x)	(((x > MAX_RD_VAL) ? 0 : \
			((x * VDD_VOLT_STEP) + VDD_BASE_VOLT) / 100))
#define WR_BUCK_VOLT(x)	((x < MIN_VOLT) ? 0 : \
			((((x) * 100) - VDD_BASE_VOLT) / VDD_VOLT_STEP))

#define BUCK1_CTRL1		0x32
#define BUCK1_CTRL2		0x33
#define BUCK2_CTRL		0x34
#define BUCK2_DVS		0x35
#define BUCK3_CTRL		0x3D
#define BUCK3_DVS		0x3E
#define BUCK4_CTRL		0x46
#define BUCK4_DVS		0x47
#define BUCK5_CTRL1		0x4F
#define BUCK5_DVS		0x50
#define BUCK6_CTRL1		0x54
#define BUCK6_CTRL2		0x55
#define BUCK7_CTRL1		0x56
#define BUCK7_CTRL2		0x57
#define BUCK8_CTRL1		0x58
#define BUCK8_CTRL2		0x59
#define BUCK9_CTRL1		0x5A
#define BUCK9_CTRL2		0x5B

#define LDO1_CTRL		0x5C
#define LDO2_CTRL1		0x5D
#define LDO3_CTRL		0x61
#define LDO4_CTRL		0x62
#define LDO5_CTRL		0x63
#define LDO6_CTRL		0x64
#define LDO7_CTRL		0x65
#define LDO8_CTRL		0x66
#define LDO9_CTRL		0x67
#define LDO10_CTRL		0x68
#define LDO11_CTRL		0x69
#define LDO12_CTRL		0x6A
#define LDO13_CTRL		0x6B
#define LDO14_CTRL		0x6C
#define LDO15_CTRL		0x6D
#define LDO16_CTRL		0x6E
#define LDO17_CTRL		0x6F
#define LDO18_CTRL		0x60
#define LDO19_CTRL		0x61
#define LDO20_CTRL		0x62
#define LDO21_CTRL		0x63
#define LDO22_CTRL		0x64
#define LDO23_CTRL		0x65
#define LDO24_CTRL		0x66
#define LDO25_CTRL		0x67
#define LDO26_CTRL		0x68
#define LDO27_CTRL		0x69
#define LDO28_CTRL		0x6A

/* LDO CTRL bit */
#define OFF			(0x0)
#define ON			(0x1)
#define OUTPUT_OFF		(~(3 << 6))
#define OUTPUT_PWREN_ON		(1 << 6)
#define OUTPUT_LOWPWR_MODE	(2 << 6)
#define OUTPUT_NORMAL_MODE	(3 << 6)

/*
 * RTC_BUF
 */
#define LOW_JITTER_EN		(0x1 << 4)
#define CP_32KHZ_EN		(0x1 << 1)
#define AP_32KHZ_EN		(0x1 << 0)

/*
 * WRSTBI
 */
#define WRSTBI_EN		(0x1 << 5)

extern void pmic_init(void);
extern void IIC0_ERead(unsigned char ChipId,
		unsigned char IicAddr, unsigned char *IicData);
extern void IIC0_EWrite(unsigned char ChipId,
		unsigned char IicAddr, unsigned char IicData);

#endif /*__PMIC_H__*/

