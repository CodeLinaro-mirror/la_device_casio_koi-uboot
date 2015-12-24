/* uboot/drivers/video/sharp_mipi_lcd.c */

#include <common.h>
#include <asm/arch/mipi_dsim.h>

#include "exynos_mipi_dsi_lowlevel.h"
#include "exynos_mipi_dsi_common.h"
#include "sharp_mipi_lcd.h"
#include "sharp_mipi_lcd_commands.h"

static void sharp_mipi_select_page(struct mipi_dsim_device *dsim, uint8_t page)
{
	struct mipi_dsim_master_ops *ops = dsim->master_ops;

	ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE_PARAM, 0xFF, page);
	udelay(300);
}

static int sharp_get_display_id1(struct mipi_dsim_device *dsim)
{
	struct mipi_dsim_master_ops *ops = dsim->master_ops;
	char read_data;

	ops->cmd_read(dsim, MIPI_DSI_DCS_READ, 0xA1, 0x01, &read_data);

	return read_data;
}

static int sharp_get_display_id2(struct mipi_dsim_device *dsim)
{
	struct mipi_dsim_master_ops *ops = dsim->master_ops;
	char read_data;

	ops->cmd_read(dsim, MIPI_DSI_DCS_READ, 0xC5, 0x01, &read_data);

	return read_data;
}

static void sharp_init_commands(struct mipi_dsim_device *dsim, int id1)
{
	struct mipi_dsim_master_ops *ops = dsim->master_ops;
	int i, id2;

	sharp_mipi_select_page(dsim, 0x24);
	id2 = sharp_get_display_id2(dsim);
	for (i = 0; i < ARRAY_SIZE(SHARP_INIT_CMDS1); i++) {
		ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE_PARAM,
			SHARP_INIT_CMDS1[i][0], SHARP_INIT_CMDS1[i][1]);
	}

	sharp_mipi_select_page(dsim, 0x20);
	if (id1 == 0x01 || id2 == 0xA1) {
		ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE_PARAM, 0xFB, 0x01);
	}
	for (i = 0; i < ARRAY_SIZE(SHARP_INIT_CMDS2); i++) {
		ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE_PARAM,
			SHARP_INIT_CMDS2[i][0], SHARP_INIT_CMDS2[i][1]);
	}

	sharp_mipi_select_page(dsim, 0x21);
	if (id1 == 0x01 || id2 == 0xA1) {
		ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE_PARAM,
			0xFB, 0x01);
	}
	for (i = 0; i < ARRAY_SIZE(SHARP_INIT_CMDS3); i++) {
		ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE_PARAM,
			SHARP_INIT_CMDS3[i][0], SHARP_INIT_CMDS3[i][1]);
	}

	sharp_mipi_select_page(dsim, 0xE0);
	ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE_PARAM,
			0x42, 0x21);
}

static void sharp_power_on_sequence(struct mipi_dsim_device *dsim)
{
	struct mipi_dsim_master_ops *ops = dsim->master_ops;
	unsigned char PWRON_CMD_01[2]	= {0xFB, 0x01 };
	unsigned char PWRON_CMD_02[2]	= {0xB3, 0x00 };
	unsigned char PWRON_CMD_03[2]	= {0xBB, 0x10 };
	unsigned char PWRON_CMD_04[2]	= {0x3A, 0x06 }; /* PIXEL FORMAT */
	unsigned char PWRON_CMD_05[6]	= {0x3B, 0x00, 0x08, 0x08, 0x20, 0x20 };
	unsigned char PWRON_CMD_06[2]	= {0x35, 0x00 }; /* TEAR ON */
	unsigned char PWRON_CMD_07[2]	= {0x11, 0x00 }; /* EXIT SLEEP MODE */

	ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE_PARAM,
		PWRON_CMD_01[0], PWRON_CMD_01[1]);

	ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE_PARAM,
		PWRON_CMD_02[0], PWRON_CMD_02[1]);

	ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE_PARAM,
		PWRON_CMD_03[0], PWRON_CMD_03[1]);

	ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE_PARAM,
		PWRON_CMD_04[0], PWRON_CMD_04[1]);

	ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE_PARAM,
		(unsigned int)PWRON_CMD_05, ARRAY_SIZE(PWRON_CMD_05));

	ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE_PARAM,
		PWRON_CMD_06[0], PWRON_CMD_06[1]);

	ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE,
		PWRON_CMD_07[0], PWRON_CMD_07[1]);
	mdelay(130);
}

static void init_lcd(struct mipi_dsim_device *dsim)
{
	int ret;

	sharp_mipi_select_page(dsim, 0x10);
	ret = sharp_get_display_id1(dsim);
	/* if device is older than PVT */
	if (ret != 0x02) {
		sharp_init_commands(dsim, ret);
		sharp_mipi_select_page(dsim, 0x10);
	}
}

void sharp_mipi_power_sequence_off(struct mipi_dsim_device *dsim)
{
	struct mipi_dsim_master_ops *ops = dsim->master_ops;

	exynos_mipi_lp_enable(dsim);
	ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE, 0x28, 0x00);
	ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE, 0x10, 0x00);
	mdelay(110);
	exynos_mipi_lp_disable(dsim);
}

static int sharp_mipi_lcd_panel_set(struct mipi_dsim_device *dsim)
{
	exynos_mipi_lp_enable(dsim);
	init_lcd(dsim);
	sharp_power_on_sequence(dsim);
	exynos_mipi_lp_disable(dsim);

	return 0;
}

static void sharp_mipi_lcd_display_enable(struct mipi_dsim_device *dsim)
{
	struct mipi_dsim_master_ops *ops = dsim->master_ops;

	ops->cmd_write(dsim, MIPI_DSI_DCS_SHORT_WRITE, 0x29, 0x00);
	mdelay(50);
}

static struct mipi_dsim_lcd_driver sharp_mipi_lcd_dsim_ddi_driver = {
	.name = "sharp_mipi_lcd",
	.id = -1,

	.mipi_panel_init = sharp_mipi_lcd_panel_set,
	.mipi_display_on = sharp_mipi_lcd_display_enable,
};

void sharp_mipi_lcd_init(void)
{
	exynos_mipi_dsi_register_lcd_driver(&sharp_mipi_lcd_dsim_ddi_driver);
}
