/*
 * Memory setup for XYREF5430 board based on EXYNOS5430
 *
 * Copyright (C) 2013 Samsung Electronics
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
#include <asm/io.h>
#include <asm/arch/dmc.h>
#include <asm/arch/clock.h>
#include <asm/arch/power.h>
#include <asm/arch/cpu.h>
#include <asm/arch/smc.h>
#include "setup.h"

#define Outp32(addr, data)	(*(volatile u32 *)(addr) = (data))
#define Inp32(addr)		(*(volatile u32 *)(addr))

void DMC_Delay(u32 x)
{
    while(--x)
	__asm ("NOP");
}

static void mem_clock_init(unsigned int memclk)
{
	volatile unsigned int regs;

	if (memclk <= 100) {
		/* DREX_FREQ_CTRL0 */
		regs = readl(0x105B1000);
		regs &= ~(0xFFFFF << 12);
		regs |= (0xF0110 << 12);
		writel(regs, 0x105B1000);
		/* CLK_MUX_SEL_MIF2 */
		writel(0x00000010, 0x105B0208);
		/* CLK_DIV_MIF2 */
		writel(0x000BB717, 0x105B0608);
		/* CLK_DIV_MIF3 */
		writel(0x00011217, 0x105B060c);
	} else {
		/* DREX_FREQ_CTRL0 */
		regs = readl(0x105B1000);
		regs &= ~(0xFFFFF << 12);
		regs |= (0x00110 << 12);
		writel(regs, 0x105B1000);
		/* CLK_MUX_SEL_MIF2 */
		writel(0x00000010, 0x105B0208);
		/* CLK_DIV_MIF2 */
		writel(0x00089511, 0x105B0608);
		/* CLK_DIV_MIF3 */
		writel(0x00011214, 0x105B060c);
	}
}
static void mem_ctrl_init_lpddr3(u32 initial)
{
	unsigned int lock_val;

#if defined(CONFIG_SMC_CMD)
	reg_arr_t reg_arr;
#endif
	if (initial) {
		mem_clock_init(50);
	}
	Outp32( 0x10400310, 0x00000021 );					 //- DREX CH0 : PIPELINE_CONFIG reg, dq_pipeline[6:4]=2, ca_pipeline[6:4]=1
	Outp32( 0x10440310, 0x00000021 );					 //- DREX CH1 : PIPELINE_CONFIG reg, dq_pipeline[6:4]=2, ca_pipeline[6:4]=1

	Outp32( 0x10400000+0x0014, 0x0 );					 //- DMC.PrechConfig0.tp_en=0x0, port_policy=0x0
	Outp32( 0x10400000+0x001C, 0xFFFFFFFF );					//- DMC.PrechConfig1 : tp_cnt3=0xFF, tp_cnt2=0xFF, tp_cnt1=0xFF, tp_cnt0=0xFF
	Outp32( 0x10440000+0x0014, 0x0 );					 //- DMC.PrechConfig0.tp_en=0x0, port_policy=0x0
	Outp32( 0x10440000+0x001C, 0xFFFFFFFF );					//- DMC.PrechConfig1 : tp_cnt3=0xFF, tp_cnt2=0xFF, tp_cnt1=0xFF, tp_cnt0=0xFF

	Outp32( 0x10400000+0x0004, 0x202600 );					  //- set dynamic powe down to OFF mode for CH0.
	Outp32( 0x10440000+0x0004, 0x202600 );					  //- set dynamic powe down to OFF mode for CH1.

	Outp32( 0x10400000+0x0018, 0x3000 );					//- CH0. DMC.PHYCONTROL0.sl_dll_dyn_con=0x0
	Outp32( 0x10440000+0x0018, 0x3000 );					//- CH1. DMC.PHYCONTROL0.sl_dll_dyn_con=0x0

	Outp32( 0x10400000+0x0000, 0xFFF1100 ); 				   //- Set CH0. DMC.PHYCONTROL.io_pd_con=0x0
	Outp32( 0x10440000+0x0000, 0xFFF1100 ); 				   //- Set CH1. DMC.PHYCONTROL.io_pd_con=0x0

	//-- PHY CH0,1 : GNR_CON0 reg, ctrl_upd_mode[31:30]=0x1, ctrl_upd_range[29:28]=0x0, ctrl_dfdqs[26]=0x1, ctrl_ddr_mode[25:24]=0x3, ctrl_fnc_fb[23:21]=0x0
	//- 						   ctrl_wrlat[20:16]=0x7(WL+1), ctrl_bstlen[12:8]=0x8, ctrl_ckdis[6]=0x0, ctrl_cmosrcv[5]=0x0, ctrl_rdlat[4:0]=0xC
	Outp32( 0x10420000, 0x4707080C );					 //- PHY0 : GNR_CON0, for 800MHz
	Outp32( 0x10460000, 0x4707080C );					 //- PHY1 : GNR_CON0, for 800MHz

	Outp32( 0x10420018, 0x0000000f );					 //- PHY0 : LP_CON0(0x18), Active HIGH signal to pull-up or down PDQS/NDQS signals.
	Outp32( 0x10460018, 0x0000000f );					 //- PHY1 : LP_CON0(0x18), Active HIGH signal to pull-up or down PDQS/NDQS signals.

	//- Execute ZQ calibration
	// Note : Don't execute ZQ calibration for PHY0
	// Note : It needs to execute ZQ calibration for only PHY1
	Outp32( 0x10420000+0x00C0, 0xE0C7304 );                    //- Set PHY0.ZQ_CON0.zq_mode_dds=0x6, Set PHY0.ZQ_CON0.zq_manual_mode[3:2]=1

	Outp32( 0x10460000+0x00C0, 0xE0C7304 );                    //- Set PHY1.ZQ_CON0.zq_mode_dds=0x6, Set PHY1.ZQ_CON0.zq_manual_mode[3:2]=1
	Outp32( 0x10460000+0x00C0, 0xE0C7306 );                    //- Set PHY1.ZQ_CON0.zq_manual_str[1]=1
	while( ( Inp32( 0x10460000+0x00C4 ) & 0x1 ) != 0x1 );	        //- Wait for PHY1.ZQ_CON1.zq_done[0]
	Outp32( 0x10460000+0x00C0, 0xE0C7304 );                    //- Set PHY1.ZQ_CON0.zq_manual_str[1]=0

	//- Update DLL Information for CH0
	Outp32( 0x10420000+0x0050, 0x1000000 );                    //- PHY0 ctrl_resync=1
	Outp32( 0x10420000+0x0050, 0x0 );                    //- PHY0 ctrl_resync=0
	//- Update DLL Information for CH1
	Outp32( 0x10460000+0x0050, 0x1000000 );                    //- PHY1 ctrl_resync=1
	Outp32( 0x10460000+0x0050, 0x0 );                    //- PHY1 ctrl_resync=0

	Outp32( 0x10420000+0x00C4, 0x3f0000 );                    //- Set PHY0.ZQ_CON1.zq_vref[21:16]=0x20
	Outp32( 0x10460000+0x00C4, 0x3f0000 );                    //- Set PHY1.ZQ_CON1.zq_vref[21:16]=0x20
	Outp32( 0x1042000c, 0x42101000 );                    //- PHY0 : CAL_CON2(0x0C), ctrl_shgate=1
	Outp32( 0x1046000c, 0x42101000 );                    //- PHY1 : CAL_CON2(0x0C), ctrl_shgate=1


	//-Setting ODT feature in DREX side for Memory ODT(LPDDR3)

	if(initial)
	{
		#if 0
		//- Disable Off after forcing max lock_value(0x1FF)
		Outp32( 0x10420000+0x00B0, 0x1010FFF0 );					//- PHY0. ctrl_force[15:7]=0x1FF
		Outp32( 0x10420000+0x00B0, 0x1010FFD0 );					//- disable ctrl_dll_on & ctrl_start for PHY0.
		Outp32( 0x10460000+0x00B0, 0x1010FFF0 );					//- PHY1. ctrl_force[15:7]=0x1FF
		Outp32( 0x10460000+0x00B0, 0x1010FFD0 );					//- disable ctrl_dll_on & ctrl_start for PHY1.

		//- Update DLL Information for CH0
		Outp32( 0x10420000+0x0050, 0x1000070 ); 				   //- PHY0 ctrl_resync=1
		Outp32( 0x10420000+0x0050, 0x70 );					  //- PHY0 ctrl_resync=0
		//- Update DLL Information for CH1
		Outp32( 0x10460000+0x0050, 0x1000070 ); 				   //- PHY1 ctrl_resync=1
		Outp32( 0x10460000+0x0050, 0x70 );					  //- PHY1 ctrl_resync=0
		#endif
	}
	Outp32( 0x10400000+0x0000, 0xFFF1100 ); 				   //- set CA Swap mode for CH0.
	Outp32( 0x10440000+0x0000, 0xFFF1100 ); 				   //- set CA Swap mode for CH1.

	Outp32( 0x10400000+0x0018, 0x3080 );					//- Set Resync Enable During PAUSE handshaking for CH0.
	Outp32( 0x10440000+0x0018, 0x3080 );					//- Set Resync Enable During PAUSE handshaking for CH1.

	Outp32( 0x10400000+0x0000, 0x1FFF1100 );					//- assert dfi_init_start for CH0
	while( ( Inp32( 0x10400000+0x0040 ) & 0x8 ) != 0x8 );			//- Wait for DMC.dfi_init_complete_ch0
	Outp32( 0x10400000+0x0000, 0xFFF1100 ); 				   //- deassert dfi_init_start for CH0

	Outp32( 0x10440000+0x0000, 0x1FFF1100 );					//- assert dfi_init_start for CH1
	while( ( Inp32( 0x10440000+0x0040 ) & 0x8 ) != 0x8 );			//- Wait for DMC.dfi_init_complete_ch1
	Outp32( 0x10440000+0x0000, 0xFFF1100 ); 				   //- deassert dfi_init_start for CH1

	//- Update DLL Information for CH0
	Outp32( 0x10420000+0x0050, 0x1000000 ); 				   //- PHY0 ctrl_resync=1
	Outp32( 0x10420000+0x0050, 0x0 );					  //- PHY0 ctrl_resync=0
	//- Update DLL Information for CH1
	Outp32( 0x10460000+0x0050, 0x1000000 ); 				   //- PHY1 ctrl_resync=1
	Outp32( 0x10460000+0x0050, 0x0 );					  //- PHY1 ctrl_resync=0


	Outp32( 0x10400000+0x0018, 0x5080 );					//- Set Recovery Time From PHY clock Gate for CH0.
	Outp32( 0x10440000+0x0018, 0x5080 );					//- Set Recovery Time From PHY clock Gate for CH1.

	Outp32( 0x10400000+0x0018, 0x5084 );					//- Drive Memory DQ Signals Enable for CH0.
	Outp32( 0x10440000+0x0018, 0x5084 );					//- Drive Memory DQ Signals Enable for CH1.

	Outp32( 0x10400004, 0x28312700 );					 //- DREX0 : num_chunk[19:18]=0x0 (1 chunk enable)
	Outp32( 0x10440004, 0x28312700 );					 //- DREX1 : num_chunk[19:18]=0x0 (1 chunk enable)

#if defined(CONFIG_SMC_CMD)
	reg_arr.set0.addr = 0x10410f10;
	reg_arr.set0.val = 0x00462323;
	reg_arr.set1.addr = 0x10410f14;
	reg_arr.set1.val = 0x00462323;
	reg_arr.set4.addr = 0x10450f10;
	reg_arr.set4.val = 0x00462323;
	reg_arr.set5.addr = 0x10450f14;
	reg_arr.set5.val = 0x00462323;
	reg_arr.set2.addr = 0x10410f00;
	reg_arr.set2.val = 0x00010004;
	reg_arr.set6.addr = 0x10450f00;
	reg_arr.set6.val = 0x00010004;
	reg_arr.set3.addr = 0x10410f20;
	reg_arr.set3.val = 0x00000001;
	reg_arr.set7.addr = 0x10450f20;
	reg_arr.set7.val = 0x00000001;
	set_secure_reg((u32)&reg_arr, 8);
#else
	Outp32( 0x10410f10, 0x00462323 );					 //-  CH0/CS0, bank_lsb[22:20]=0x1(column low size=512B), bit_sel[17:16]=0x2(bit position=[24:22] or if rank_inter_en ->[25:22])
	Outp32( 0x10410f14, 0x00462323 );					 //-  CH0/CS1, bank_lsb[22:20]=0x1(column low size=512B), bit_sel[17:16]=0x2(bit position=[24:22] or if rank_inter_en ->[25:22])
	Outp32( 0x10450f10, 0x00462323 );					 //-  CH1/CS0, bank_lsb[22:20]=0x1(column low size=512B), bit_sel[17:16]=0x2(bit position=[24:22] or if rank_inter_en ->[25:22])
	Outp32( 0x10450f14, 0x00462323 );					 //-  CH0/CS1, bank_lsb[22:20]=0x1(column low size=512B), bit_sel[17:16]=0x2(bit position=[24:22] or if rank_inter_en ->[25:22])

	Outp32( 0x10410f00, 0x00010004 );					 //-  DREX0 chunk_start[23:16]=0x1 means that chunk base is 0x2(0x20000000), chunk_end[7:0]=0x4 means that chunk base is 0x9(0x90000000)
	Outp32( 0x10450f00, 0x00010004 );					 //-  DREX0 chunk_start[23:16]=0x1 means that chunk base is 0x2(0x20000000), chunk_end[7:0]=0x4 means that chunk base is 0x9(0x90000000)

	Outp32( 0x10410f20, 0x00000001 );					 //-  chip0_size[7:0]=0x1 (chip size is 512MB)
	Outp32( 0x10450f20, 0x00000001 );					 //-  chip0_size[7:0]=0x1 (chip size is 512MB)

#endif
	Outp32( 0x104000E0, 0x00000001 );					 //-  DREX0 Timing Parameter Set #0 Enable
	Outp32( 0x104400E0, 0x00000001 );					 //-  DREX1 Timing Parameter Set #0 Enable

	Outp32( 0x10400020, 0x00001818 );					 //-  DREX0 : ACLK/CCLK=400MHz, CLK2X=800MHz(on SILICON), t_rfcpb1[13:8]=60ns/2.5ns=24(0x18)(for timing set #1), t_rfcpb0[5:0]=60ns/2.5ns=24(0x18)(for timing set #0)
	Outp32( 0x10440020, 0x00001818 );					 //-  DREX1 : ACLK/CCLK=400MHz, CLK2X=800MHz(on SILICON), t_rfcpb1[13:8]=60ns/2.5ns=24(0x18)(for timing set #1), t_rfcpb0[5:0]=60ns/2.5ns=24(0x18)(for timing set #0)

	Outp32( 0x10400030, 0x0005002E );					 //-  DREX0 : rclk=24MHz, t_refipb=0x4875us*24MHz=11(0xB), t_refi=3.9us*24MHz(0x5D)
	Outp32( 0x10440030, 0x0005002E );					 //-  DREX1 : rclk=24MHz, t_refipb=0x4875us*24MHz=11(0xB), t_refi=3.9us*24MHz(0x5D)

	Outp32( 0x10400044, 0x00002270 );					 //-  DREX0, ETCTIMING, t_mrr[13:12]=0x2(for LPDDR3), t_srr[11:10]=0x2(for WideIO), t_src[7:4]=0x7(for WideIO)
	Outp32( 0x10440044, 0x00002270 );					 //-  DREX1, ETCTIMING, t_mrr[13:12]=0x2(for LPDDR3), t_srr[11:10]=0x2(for WideIO), t_src[7:4]=0x7(for WideIO)

	Outp32( 0x1040004C, 0x00000003 );					 //-  DREX0, RDFETCH0(timing parameter set #0)
	Outp32( 0x1044004C, 0x00000003 );					 //-  DREX1, RDFETCH0(timing parameter set #0)

	Outp32( 0x10400034, 0x345A96D3 );					 //-  TIMINGROW0 : DREX0, CLK2X=800MHz
	Outp32( 0x10440034, 0x345A96D3 );					 //-  TIMINGROW0 : DREX1, CLK2X=800MHz
	Outp32( 0x10400038, 0x3630065C );					 //-  TIMINGDATA0 : DREX0, CLK2X=800MHz
	Outp32( 0x10440038, 0x3630065C );					 //-  TIMINGDATA0 : DREX1, CLK2X=800MHz
	Outp32( 0x1040003C, 0x50380336 );					 //-  TIMINGPOWER0 : DREX0, CLK2X=800MHz
	Outp32( 0x1044003C, 0x50380336 );					 //-  TIMINGPOWER0 : DREX1, CLK2X=800MHz
	Outp32( 0x10400058, 0x50000000 );					 //-  TermControl0 : DREX0, CLK2X=800MHz
	Outp32( 0x10440058, 0x50000000 );					 //-  TermControl0 : DREX1, CLK2X=800MHz

	Outp32( 0x10400050, 0x00000003 );					 //-  DREX0, RDFETCH1(timing parameter set #1)
	Outp32( 0x10440050, 0x00000003 );					 //-  DREX1, RDFETCH1(timing parameter set #1)
	Outp32( 0x104000E4, 0x345A96D3 );					 //-  TIMINGROW1 : DREX0, CLK2X=800MHz
	Outp32( 0x104400E4, 0x345A96D3 );					 //-  TIMINGROW1 : DREX1, CLK2X=800MHz
	Outp32( 0x104000E8, 0x3630065C );					 //-  TIMINGDATA1 : DREX0, CLK2X=800MHz
	Outp32( 0x104400E8, 0x3630065C );					 //-  TIMINGDATA1 : DREX1, CLK2X=800MHz
	Outp32( 0x104000EC, 0x50380336 );					 //-  TIMINGPOWER1 : DREX0, CLK2X=800MHz
	Outp32( 0x104400EC, 0x50380336 );					 //-  TIMINGPOWER1 : DREX1, CLK2X=800MHz
	Outp32( 0x1040005C, 0x50000000 );					 //-  TermControl1 : DREX0, CLK2X=800MHz
	Outp32( 0x1044005C, 0x50000000 );					 //-  TermControl1 : DREX1, CLK2X=800MHz

	Outp32( 0x10400060, 0x00ff4b20 );					 //-  DREX0 : Setting QOSCONTROL0 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10400068, 0x00ffc0c0 );					 //-  DREX0 : Setting QOSCONTROL1 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10400070, 0x00ff5d10 );					 //-  DREX0 : Setting QOSCONTROL2 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10400078, 0x00ffb130 );					 //-  DREX0 : Setting QOSCONTROL3 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10400080, 0x00ff61f0 );					 //-  DREX0 : Setting QOSCONTROL4 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10400088, 0x00ff0fc0 );					 //-  DREX0 : Setting QOSCONTROL5 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10400090, 0x00fff680 );					 //-  DREX0 : Setting QOSCONTROL6 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10400098, 0x00ff2160 );					 //-  DREX0 : Setting QOSCONTROL7 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104000a0, 0x00ff6dd0 );					 //-  DREX0 : Setting QOSCONTROL8 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104000a8, 0x00ff93c0 );					 //-  DREX0 : Setting QOSCONTROL9 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104000b0, 0x00ff2330 );					 //-  DREX0 : Setting QOSCONTROL10 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104000b8, 0x00fffd60 );					 //-  DREX0 : Setting QOSCONTROL11 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104000c0, 0x00ff48f0 );					 //-  DREX0 : Setting QOSCONTROL12 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104000c8, 0x00ffd750 );					 //-  DREX0 : Setting QOSCONTROL13 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104000d0, 0x00ff4580 );					 //-  DREX0 : Setting QOSCONTROL14 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104000d8, 0x000f6920 );					 //-  DREX0 : Setting QOSCONTROL15 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10440060, 0x00ff4b20 );					 //-  DREX1 : Setting QOSCONTROL0 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10440068, 0x00ffc0c0 );					 //-  DREX1 : Setting QOSCONTROL1 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10440070, 0x00ff5d10 );					 //-  DREX1 : Setting QOSCONTROL2 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10440078, 0x00ffb130 );					 //-  DREX1 : Setting QOSCONTROL3 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10440080, 0x00ff61f0 );					 //-  DREX1 : Setting QOSCONTROL4 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10440088, 0x00ff0fc0 );					 //-  DREX1 : Setting QOSCONTROL5 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10440090, 0x00fff680 );					 //-  DREX1 : Setting QOSCONTROL6 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x10440098, 0x00ff2160 );					 //-  DREX1 : Setting QOSCONTROL7 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104400a0, 0x00ff6dd0 );					 //-  DREX1 : Setting QOSCONTROL8 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104400a8, 0x00ff93c0 );					 //-  DREX1 : Setting QOSCONTROL9 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104400b0, 0x00ff2330 );					 //-  DREX1 : Setting QOSCONTROL10 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104400b8, 0x00fffd60 );					 //-  DREX1 : Setting QOSCONTROL11 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104400c0, 0x00ff48f0 );					 //-  DREX1 : Setting QOSCONTROL12 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104400c8, 0x00ffd750 );					 //-  DREX1 : Setting QOSCONTROL13 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104400d0, 0x00ff4580 );					 //-  DREX1 : Setting QOSCONTROL14 : [27:16]=cfg_qos_th, [11:0]=cfg_qos
	Outp32( 0x104400d8, 0x000f6920 );					 //-  DREX1 : Setting QOSCONTROL15 : [27:16]=cfg_qos_th, [11:0]=cfg_qos

	Outp32( 0x10400000+0x0100, 0x0 );					 //- CH0 brbrsvcontrol
	Outp32( 0x10440000+0x0100, 0x0 );					 //- CH1 brbrsvcontrol
	Outp32( 0x10400000+0x0104, 0x88888888 );					//- CH0 brbrsvconfig
	Outp32( 0x10440000+0x0104, 0x88888888 );					//- CH1 brbrsvconfig

	//-----------------------------------------------------------------------
	//--- PHASE 2 : Issuing DIRECTCMD, for LPDDR3 @ 0x800			   ---
	//-----------------------------------------------------------------------
	if(initial)
	{
		//- [DREX0]
		//-------------------------------------------
		//- [CS0]
		Outp32( 0x10400010, 0x07000000 );					 //-  NOP
		DMC_Delay(0x100); //- wait 1ms
		Outp32( 0x10400010, 0x00071C00 );					 //-  MR63(MA[7:0]=0x3F), Reset
		DMC_Delay(0x10000); //- wait 100ms
		Outp32( 0x10400010, 0x00010BFC );					 //-  MR10(MA[7:0]=0x0A), Calibration, OP[7:0]=0xFF(Calibration command after initialization)
		DMC_Delay(0x10000); //- wait 100ms
		Outp32( 0x10400010, 0x00000868 );					 //-  MR2 (MA[7:0]=0x02), RL/WL 	 , RL&WL=OP[3:0]=0xA(RL/WL=12/6,for 800MHz), nWRE=OP[4]=1 (WR > 9(600MHz))
		Outp32( 0x10400010, 0x0000050C );					 //-  MR1 (MA[7:0]=0x01), nWR		 , BL=OP[2:0]=0x3, nWR=OP[7:5]=2 (for 800MHz)

		//- [CS1]
		Outp32( 0x10400010, 0x07100000 );					 //-  NOP
		DMC_Delay(0x100); //- wait 1ms
		Outp32( 0x10400010, 0x00171C00 );					 //-  MR63(MA[7:0]=0x3F), Reset
		DMC_Delay(0x10000); //- wait 100ms
		Outp32( 0x10400010, 0x00110BFC );					 //-  MR10(MA[7:0]=0x0A), Calibration, OP[7:0]=0xFF(Calibration command after initialization)
		DMC_Delay(0x10000); //- wait 100ms
		Outp32( 0x10400010, 0x00100868 );					 //-  MR2 (MA[7:0]=0x02), RL/WL 	 , RL&WL=OP[3:0]=0xA(RL/WL=12/6,for 800MHz), nWRE=OP[4]=1 (WR > 9(600MHz))
		Outp32( 0x10400010, 0x0010050C );					 //-  MR1 (MA[7:0]=0x01), nWR		 , BL=OP[2:0]=0x3, nWR=OP[7:5]=2 (for 800MHz)
		//-------------------------------------------

		//- [DREX1]
		//-------------------------------------------
		//- [CS0]
		Outp32( 0x10440010, 0x07000000 );					 //-  NOP
		DMC_Delay(0x100); //- wait 1ms
		Outp32( 0x10440010, 0x00071C00 );					 //-  MR63(MA[7:0]=0x3F), Reset
		DMC_Delay(0x10000); //- wait 100ms
		Outp32( 0x10440010, 0x00010BFC );					 //-  MR10(MA[7:0]=0x0A), Calibration, OP[7:0]=0xFF(Calibration command after initialization)
		DMC_Delay(0x10000); //- wait 100ms
		Outp32( 0x10440010, 0x00000868 );					 //-  MR2 (MA[7:0]=0x02), RL/WL 	 , RL&WL=OP[3:0]=0xA(RL/WL=12/6,for 800MHz), nWRE=OP[4]=1 (WR > 9(600MHz))
		Outp32( 0x10440010, 0x0000050C );					 //-  MR1 (MA[7:0]=0x01), nWR		 , BL=OP[2:0]=0x3, nWR=OP[7:5]=2 (for 800MHz)

		//- [CS1]
		Outp32( 0x10440010, 0x07100000 );					 //-  NOP
		DMC_Delay(0x100); //- wait 1ms
		Outp32( 0x10440010, 0x00171C00 );					 //-  MR63(MA[7:0]=0x3F), Reset
		DMC_Delay(0x10000); //- wait 100ms
		Outp32( 0x10440010, 0x00110BFC );					 //-  MR10(MA[7:0]=0x0A), Calibration, OP[7:0]=0xFF(Calibration command after initialization)
		DMC_Delay(0x10000); //- wait 100ms
		Outp32( 0x10440010, 0x00100868 );					 //-  MR2 (MA[7:0]=0x02), RL/WL 	 , RL&WL=OP[3:0]=0xA(RL/WL=12/6,for 800MHz), nWRE=OP[4]=1 (WR > 9(600MHz))
		Outp32( 0x10440010, 0x0010050C );					 //-  MR1 (MA[7:0]=0x01), nWR		 , BL=OP[2:0]=0x3, nWR=OP[7:5]=2 (for 800MHz)
		//-------------------------------------------

		//*** Setting Memory Driver Strength & ODT Termination ***
		//---------------------------------------------------------------
		//- DS : 0x1 : 34.3 ohm typical pull-down/pull-up
		//- DS : 0x2 : 40 ohm typical pull-down/pull-up (default)
		//- DS : 0x3 : 48 ohm typical pull-down/pull-up
		//- DS : 0x9 : 34.3 ohm typical pull-down/40 ohm typical pull-up
		//- DS : 0xA : 40 ohm typical pull-down/48 ohm typical pull-up
		//- DS : 0xB : 34.3 ohm typical pull-down/48 ohm typical pull-up
		//- ODT Term : 0x0 : Disable (disable)
		//- ODT Term : 0x1 : RZQ/4(60 ohm, for 933MHz / 1066MHz)
		//- ODT Term : 0x2 : RZQ/2(120 ohm)
		//- ODT Term : 0x3 : RZQ/1(240 ohm)
		//---------------------------------------------------------------
		//- Selection of Memory Option : DS -> 0x2,   ODT Termination -> 0x0
		Outp32( (0x10400000+0x0010), 0xC08 );					 //- CH0, CS0. mr3 command
		DMC_Delay(0x100); //- wait 1ms
		Outp32( (0x10400000+0x0010), 0x10C00 ); 				   //- CH0, CS0. mr11 command
		DMC_Delay(0x10000); //- wait 100ms
		Outp32( (0x10400000+0x0010), 0x100C08 );					//- CH0, CS1. mr3 command
		DMC_Delay(0x100); //- wait 1ms
		Outp32( (0x10400000+0x0010), 0x110C00 );					//- CH0, CS1. mr11 command
		DMC_Delay(0x10000); //- wait 100ms
		Outp32( (0x10440000+0x0010), 0xC08 );					 //- CH1, CS0. mr3 command
		DMC_Delay(0x100); //- wait 1ms
		Outp32( (0x10440000+0x0010), 0x10C00 ); 				   //- CH1, CS0. mr11 command
		DMC_Delay(0x10000); //- wait 100ms
		Outp32( (0x10440000+0x0010), 0x100C08 );					//- CH1, CS1. mr3 command
		DMC_Delay(0x100); //- wait 1ms
		Outp32( (0x10440000+0x0010), 0x110C00 );					//- CH1, CS1. mr11 command
		DMC_Delay(0x10000); //- wait 100ms
	}

	Outp32( 0x10420020, 0x0 );					  //-  PHY0 : OFFSETR_CON0 : offsetr3=0x08,offsetr2=0x08,offsetr1=0x08,offsetr0=0x08
	Outp32( 0x10420030, 0x0 );					  //-  PHY0 : OFFSETW_CON0 : offsetw3=0x08,offsetw2=0x08,offsetw1=0x08,offsetw0=0x08
	Outp32( 0x10420050, 0x0 );					  //-  PHY0 OFFSETD_CON0(0x50).upd_mode=0(PHY-Initiated Update Mode), offsetd=0x08
	Outp32( 0x10460020, 0x0 );					  //-  PHY1 : OFFSETR_CON0 : offsetr3=0x08,offsetr2=0x08,offsetr1=0x08,offsetr0=0x08
	Outp32( 0x10460030, 0x0 );					  //-  PHY1 : OFFSETW_CON0 : offsetw3=0x08,offsetw2=0x08,offsetw1=0x08,offsetw0=0x08
	Outp32( 0x10460050, 0x0 );					  //-  PHY1 OFFSETD_CON0(0x50).upd_mode=0(PHY-Initiated Update Mode), offsetd=0x08

	//- Update DLL Information for CH0
	Outp32( 0x10420000+0x0050, 0x1000000 ); 				   //- PHY0 ctrl_resync=1
	Outp32( 0x10420000+0x0050, 0x0 );					 //- PHY0 ctrl_resync=0
	//- Update DLL Information for CH1
	Outp32( 0x10460000+0x0050, 0x1000000 ); 				   //- PHY1 ctrl_resync=1
	Outp32( 0x10460000+0x0050, 0x0 );					 //- PHY1 ctrl_resync=0


	//-----------------------------------------------------------------------
	//--- Executing DLL locking Process 								  ---
	//--- And Then, 													  ---
	//--- If training is required, Please execute it.					  ---
	//-----------------------------------------------------------------------
	if (initial) {
		mem_clock_init(800);
	}

	Outp32( 0x10420000+0x00B0, 0x10100010 );					//-  PHY0 : ctrl_dll_on[5] = 0, ctrl_start = 0
	Outp32( 0x10420000+0x00B0, 0x10100030 );					//-  PHY0 : ctrl_dll_on[5] = 1
	Outp32( 0x10420000+0x00B0, 0x10100070 );					//-  PHY0 : ctrl_start[6] = 1
	while( ( Inp32( 0x10420000+0x00B4 ) & 0x5 ) != 0x5 );			//- Wait until PHY0. DLL is locked!
	// Open for only EVT0 Silicon, the code below is to force lock value for System Power Mode
	lock_val = (Inp32(0x10420000+0x00B4) >> 8) & 0x1FF;
	Outp32(0x10420000+0x00B0, (Inp32(0x10420000+0x00B0)&~(0x1FF<<7))|(lock_val<<7));		//- PHY0 : forcing lock value
	Outp32(0x10420000+0x00B0, Inp32(0x10420000+0x00B0)&~(0x1<<5));							//- PHY0 : ctrl_dll_on=0

	Outp32( 0x10460000+0x00B0, 0x1010FF90 );					//-  PHY1 : ctrl_dll_on[5] = 0, ctrl_start = 0
	Outp32( 0x10460000+0x00B0, 0x1010FFB0 );					//-  PHY1 : ctrl_dll_on[5] = 1
	Outp32( 0x10460000+0x00B0, 0x1010FFF0 );					//-  PHY1 : ctrl_start[6] = 1
	while( ( Inp32( 0x10460000+0x00B4 ) & 0x5 ) != 0x5 );			//- Wait until PHY1. DLL is locked!
	// Open for only EVT0 Silicon, the code below is to force lock value for System Power Mode
	lock_val = (Inp32(0x10460000+0x00B4) >> 8) & 0x1FF;
	Outp32(0x10460000+0x00B0, (Inp32(0x10460000+0x00B0)&~(0x1FF<<7))|(lock_val<<7));		//- PHY1 : forcing lock value
	Outp32(0x10460000+0x00B0, Inp32(0x10460000+0x00B0)&~(0x1<<5));							//- PHY1 : ctrl_dll_on=0

	//- Update DLL Information for CH0
	Outp32( 0x10420000+0x0050, 0x1000000 ); 				   //- PHY0 ctrl_resync=1
	Outp32( 0x10420000+0x0050, 0x0 );					 //- PHY0 ctrl_resync=0
	//- Update DLL Information for CH1
	Outp32( 0x10460000+0x0050, 0x1000000 ); 				   //- PHY1 ctrl_resync=1
	Outp32( 0x10460000+0x0050, 0x0 );					 //- PHY1 ctrl_resync=0


	Outp32( 0x10400000+0x0014, 0x0 );					 //- DMC.PrechConfig0.tp_en=0x0, port_policy=0x0
	Outp32( 0x10400000+0x001C, 0xFFFFFFFF );					//- DMC.PrechConfig1 : tp_cnt3=0xFF, tp_cnt2=0xFF, tp_cnt1=0xFF, tp_cnt0=0xFF
	Outp32( 0x10440000+0x0014, 0x0 );					 //- DMC.PrechConfig0.tp_en=0x0, port_policy=0x0
	Outp32( 0x10440000+0x001C, 0xFFFFFFFF );					//- DMC.PrechConfig1 : tp_cnt3=0xFF, tp_cnt2=0xFF, tp_cnt1=0xFF, tp_cnt0=0xFF

	Outp32( 0x10400000+0x0028, 0xFFFF00FF );					//- DMC.PWRDNCONFIG.dsref_cnt=0xFFFF0000
	Outp32( 0x10400000+0x0004, 0x28312720 );					//- Set DMC.MEMCONTROL.dsref_en=0x20
	Outp32( 0x10440000+0x0028, 0xFFFF00FF );					//- DMC.PWRDNCONFIG.dsref_cnt=0xFFFF0000
	Outp32( 0x10440000+0x0004, 0x28312720 );					//- Set DMC.MEMCONTROL.dsref_en=0x20

	Outp32( 0x10400000+0x0028, 0xFFFF00FF );					//- Set Channel0. DMC.PWRDNCONFIG.dpwrdn_cyc=0xFF
	Outp32( 0x10400000+0x0004, 0x28312722 );					//- Set Channel0. DMC.MEMCONTROL.dpwrdn_en=0x2, dpwrdn_type=0x0
	Outp32( 0x10440000+0x0028, 0xFFFF00FF );					//- Set Channel1. DMC.PWRDNCONFIG.dpwrdn_cyc=0xFF
	Outp32( 0x10440000+0x0004, 0x28312722 );					//- Set Channel1. DMC.MEMCONTROL.dpwrdn_en=0x2, dpwrdn_type=0x0

	Outp32( 0x10400000+0x0004, 0x20312723 );					//- Channel0. DMC.MEMCONTROL.clk_stop_en=0x1
	Outp32( 0x10440000+0x0004, 0x20312723 );					//- Channel1. DMC.MEMCONTROL.clk_stop_en=0x1

	Outp32( 0x10400000+0x0018, 0x5086 );					//- CH0. DMC.PHYCONTROL0.sl_dll_dyn_con=0x1
	Outp32( 0x10440000+0x0018, 0x5086 );					//- CH1. DMC.PHYCONTROL0.sl_dll_dyn_con=0x1

	Outp32( 0x10400000+0x0000, 0xFFF1180 ); 				   //- Set CH0. DMC.PHYCONTROL.io_pd_con=0x2
	Outp32( 0x10440000+0x0000, 0xFFF1180 ); 				   //- Set CH1. DMC.PHYCONTROL.io_pd_con=0x2

	Outp32( 0x10400000+0x0000, 0xFFF11A0 ); 				   //- CH0. aref enabled
	Outp32( 0x10440000+0x0000, 0xFFF11A0 ); 				   //- CH1. aref enabled

	Outp32( 0x10400000+0x0400, 0x1 );					 //- CH0. all init complete!
	Outp32( 0x10440000+0x0400, 0x1 );					 //- CH1. all init complete!

	Outp32( 0x10400000+0x0008, 0x3F );					  //- CH0 Clock Gating Setting!
	Outp32( 0x10400000+0x0004, 0x28312722 );					//- Channel0. DMC.MEMCONTROL.clk_stop_en=0x0
	Outp32( 0x10440000+0x0008, 0x3F );					  //- CH1 Clock Gating Setting!
	Outp32( 0x10440000+0x0004, 0x28312722 );					//- Channel1. DMC.MEMCONTROL.clk_stop_en=0x0

	//- Gating PHY0,1 clock source for SFR and logic not changing after DRAM initialization
	//- The function above is possible to reduce dynamic power consumption of PHY0,1
	//- Actually, Clock Source fof idle logic & SFR during dynamic operation is gated.
	//- When DRAM operation is idle, CG gating function of DREX operate to reduce MIF Power during idle.
	Outp32( 0x10420000+0x0018, 0x100F );                    //- PHY0. Wrapper Power Mode Setting : LP_CON0[12] = wrapper_pd = 0x1
	Outp32( 0x10460000+0x0018, 0x100F );                    //- PHY1. Wrapper Power Mode Setting : LP_CON0[12] = wrapper_pd = 0x1
	return;
}

void mem_ctrl_init()
{
	unsigned int wakeup_stat;

	wakeup_stat = readl(EXYNOS5430_POWER_BASE + INFORM1_OFFSET);
	if (wakeup_stat == S5P_CHECK_SLEEP) {
		mem_ctrl_init_lpddr3(0);
	} else {
		mem_ctrl_init_lpddr3(1);
	}
}
