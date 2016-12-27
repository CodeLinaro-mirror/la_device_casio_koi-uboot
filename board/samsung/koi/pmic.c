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

#include <common.h>
#include "pmic.h"
#include "smdk3250_val.h"

void Delay(void)
{
	unsigned long i;
	for(i=0;i<DELAY;i++);
}

void IIC0_SCLH_SDAH(void)
{
	IIC0_ESCL_Hi;
	IIC0_ESDA_Hi;
	Delay();
}

void IIC0_SCLH_SDAL(void)
{
	IIC0_ESCL_Hi;
	IIC0_ESDA_Lo;
	Delay();
}

void IIC0_SCLL_SDAH(void)
{
	IIC0_ESCL_Lo;
	IIC0_ESDA_Hi;
	Delay();
}

void IIC0_SCLL_SDAL(void)
{
	IIC0_ESCL_Lo;
	IIC0_ESDA_Lo;
	Delay();
}

void IIC0_ELow(void)
{
	IIC0_SCLL_SDAL();
	IIC0_SCLH_SDAL();
	IIC0_SCLH_SDAL();
	IIC0_SCLL_SDAL();
}

void IIC0_EHigh(void)
{
	IIC0_SCLL_SDAH();
	IIC0_SCLH_SDAH();
	IIC0_SCLH_SDAH();
	IIC0_SCLL_SDAH();
}

void IIC0_EStart(void)
{
	IIC0_SCLH_SDAH();
	IIC0_SCLH_SDAL();
	Delay();
	IIC0_SCLL_SDAL();
}

void IIC0_EEnd(void)
{
	IIC0_SCLL_SDAL();
	IIC0_SCLH_SDAL();
	Delay();
	IIC0_SCLH_SDAH();
}

void IIC0_EAck_write(void)
{
	unsigned long ack;

	IIC0_ESDA_INP;			// Function <- Input

	IIC0_ESCL_Lo;
	Delay();
	IIC0_ESCL_Hi;
	Delay();
	ack = GPD1DAT;
	IIC0_ESCL_Hi;
	Delay();
	IIC0_ESCL_Hi;
	Delay();

	IIC0_ESDA_OUTP;			// Function <- Output (SDA)

	ack = (ack>>0)&0x1;
//	while(ack!=0);

	IIC0_SCLL_SDAL();
}

void IIC0_EAck_read(void)
{
	IIC0_ESDA_OUTP;			// Function <- Output

	IIC0_ESCL_Lo;
	IIC0_ESCL_Lo;
	IIC0_ESDA_Hi;
	IIC0_ESCL_Hi;
	IIC0_ESCL_Hi;

	IIC0_ESDA_INP;			// Function <- Input (SDA)

	IIC0_SCLL_SDAL();
}

void IIC0_ESetport(void)
{
	GPD1PUD &= ~(0xf<<0);	// Pull Up/Down Disable	SCL, SDA

	IIC0_ESCL_Hi;
	IIC0_ESDA_Hi;

	IIC0_ESCL_OUTP;		// Function <- Output (SCL)
	IIC0_ESDA_OUTP;		// Function <- Output (SDA)

	Delay();
}

void IIC0_EWrite (unsigned char ChipId, unsigned char IicAddr, unsigned char IicData)
{
	unsigned long i;

	IIC0_EStart();

////////////////// write chip id //////////////////
	for(i = 7; i>0; i--)
	{
		if((ChipId >> i) & 0x0001)
			IIC0_EHigh();
		else
			IIC0_ELow();
	}

	IIC0_ELow();	// write

	IIC0_EAck_write();	// ACK

////////////////// write reg. addr. //////////////////
	for(i = 8; i>0; i--)
	{
		if((IicAddr >> (i-1)) & 0x0001)
			IIC0_EHigh();
		else
			IIC0_ELow();
	}

	IIC0_EAck_write();	// ACK

////////////////// write reg. data. //////////////////
	for(i = 8; i>0; i--)
	{
		if((IicData >> (i-1)) & 0x0001)
			IIC0_EHigh();
		else
			IIC0_ELow();
	}

	IIC0_EAck_write();	// ACK

	IIC0_EEnd();
}

void IIC0_ERead (unsigned char ChipId, unsigned char IicAddr, unsigned char *IicData)
{
	unsigned long i, reg;
	unsigned char data = 0;

	IIC0_EStart();

////////////////// write chip id //////////////////
	for(i = 7; i>0; i--)
	{
		if((ChipId >> i) & 0x0001)
			IIC0_EHigh();
		else
			IIC0_ELow();
	}

	IIC0_ELow();	// write

	IIC0_EAck_write();	// ACK

////////////////// write reg. addr. //////////////////
	for(i = 8; i>0; i--)
	{
		if((IicAddr >> (i-1)) & 0x0001)
			IIC0_EHigh();
		else
			IIC0_ELow();
	}

	IIC0_EAck_write();	// ACK

	IIC0_EStart();

////////////////// write chip id //////////////////
	for(i = 7; i>0; i--)
	{
		if((ChipId >> i) & 0x0001)
			IIC0_EHigh();
		else
			IIC0_ELow();
	}

	IIC0_EHigh();	// read

	IIC0_EAck_write();	// ACK

////////////////// read reg. data. //////////////////
	IIC0_ESDA_INP;

	IIC0_ESCL_Lo;
	IIC0_ESCL_Lo;
	Delay();

	for(i = 8; i>0; i--)
	{
		IIC0_ESCL_Lo;
		IIC0_ESCL_Lo;
		Delay();
		IIC0_ESCL_Hi;
		IIC0_ESCL_Hi;
		Delay();
		reg = GPD1DAT;
		IIC0_ESCL_Hi;
		IIC0_ESCL_Hi;
		Delay();
		IIC0_ESCL_Lo;
		IIC0_ESCL_Lo;
		Delay();
		reg = (reg >> 0) & 0x1;

		data |= reg << (i-1);
	}

	IIC0_EAck_read();	// ACK
	IIC0_ESDA_OUTP;

	IIC0_EEnd();

	*IicData = data;
}

void pmic_init(void)
{
	unsigned char rtc_ctrl;
	unsigned char wrstbi_ctrl;

	IIC0_ESetport();

	/* enable low_jitter, CP, AP at RTC_BUF */
	IIC0_EWrite(S2MPS14_WR_ADDR, WRSTBI, 0x20);
#if defined(CONFIG_PMIC_WAIT_LOW_JITTER)
	IIC0_EWrite(S2MPS14_WR_ADDR, RTC_BUF, 0x09);
#else
	IIC0_EWrite(S2MPS14_WR_ADDR, RTC_BUF, 0x13);
#endif
	IIC0_EWrite(S2MPS14_WR_ADDR, BUCK2_OUT,
			WR_BUCK_VOLT(CONFIG_ARM_VOLT) + VDD_BASE_OFFSET);
}

void pmic_enable_low_jitter(void)
{
	unsigned char rtc_buf;

	IIC0_ERead(S2MPS14_WR_ADDR, RTC_BUF, &rtc_buf);
	rtc_buf |= (1 << 4);
	IIC0_EWrite(S2MPS14_WR_ADDR, RTC_BUF, rtc_buf);
}

int get_boot_cause(void)
{
	unsigned int temp = SW_RST_STAT_REG;
	printf("Boot Cause =0x%x\n",temp);

	if(temp & (1<<PINRESET_RESET))
		return PINRESET_RESET;
	else if(temp & (1<<WARM_RESET))
		return WARM_RESET;
	else if(temp & (1<<SOFTWARE_RESET))
		return SOFTWARE_RESET;
	else
		return -1;
	return -1;
}

void pmic_enable_usb(void)
{
	unsigned char ldo_ctrl;

	IIC0_ESetport();

	/* enable LDO6  : enable VDD_USB_AP */
	IIC0_ERead(S2MPS14_WR_ADDR, 0x28, &ldo_ctrl);
	ldo_ctrl |= OUTPUT_NORMAL_MODE;
	IIC0_EWrite(S2MPS14_WR_ADDR, 0x28, ldo_ctrl);

	/* enable LDO8  : enable AVDD33_UOTG */
	IIC0_ERead(S2MPS14_WR_ADDR, 0x2A, &ldo_ctrl);
	ldo_ctrl |= OUTPUT_NORMAL_MODE;
	IIC0_EWrite(S2MPS14_WR_ADDR, 0x2A, ldo_ctrl);
}

void pmic_set_ldo2_voltage(void)
{
	unsigned char ldo_ctrl;

	IIC0_ESetport();

	IIC0_EWrite(S2MPS14_WR_ADDR, 0x24, 0x67);
}

#ifdef CONFIG_USE_LCD
void pmic_turnon_vdd_lcd(void)
{
	unsigned char ldo_ctrl;

	IIC0_ESetport();

	/* enable LDO6  : enable supply for mipi */
	IIC0_ERead(S2MPS14_WR_ADDR, 0x28, &ldo_ctrl);
	ldo_ctrl |= OUTPUT_NORMAL_MODE;
	IIC0_EWrite(S2MPS14_WR_ADDR, 0x28, ldo_ctrl);

	/* enable LDO20 : VCC_1.8V_LCD */
	IIC0_ERead(S2MPS14_WR_ADDR, 0x36, &ldo_ctrl);
	ldo_ctrl |= OUTPUT_PWREN_ON;
	IIC0_EWrite(S2MPS14_WR_ADDR, 0x36, ldo_ctrl);

	mdelay(10);
	/* enable LDO16 : VCC_LCD_3.1V */
	IIC0_ERead(S2MPS14_WR_ADDR, 0x32, &ldo_ctrl);
	ldo_ctrl = 52;	/* PET nishino ADD 52=(3.1V-1.8V)/0.025V */
	ldo_ctrl |= OUTPUT_PWREN_ON;
	IIC0_EWrite(S2MPS14_WR_ADDR, 0x32, ldo_ctrl);
}

void pmic_turnoff_vdd_lcd(void)
{
	unsigned char ldo_ctrl;

	IIC0_ESetport();

	/* disable LDO16 : VCC_LCD_3.3V */
	IIC0_ERead(S2MPS14_WR_ADDR, 0x32, &ldo_ctrl);
	ldo_ctrl &= ~OUTPUT_PWREN_ON;
	IIC0_EWrite(S2MPS14_WR_ADDR, 0x32, ldo_ctrl);

	mdelay(10);
	/* disable LDO20 : VCC_1.8V_LCD */
	IIC0_ERead(S2MPS14_WR_ADDR, 0x36, &ldo_ctrl);
	ldo_ctrl &= ~OUTPUT_PWREN_ON;
	IIC0_EWrite(S2MPS14_WR_ADDR, 0x36, ldo_ctrl);
}
#endif
