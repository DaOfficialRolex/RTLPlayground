/*
 * sw3: Sodola SL902-SWTGW218AS (PCB SWTG018AS-V2.1.0), pinned to the profile
 * sw3 runs and was tested with: upstream's PCB_SWTG018AS_V2_1_0 as of
 * 2026-11-07 (reset GPIO54, SWTG018AS LED mux). On 2026-11-08 upstream replaced
 * it with PCB_SWTG018AS_V2_1_0_19030, written for the XikeStor SKS3200-8E1X
 * board (reset GPIO48, different LEDs), and dropped the SWTGW218AS mapping.
 *
 * Carried over unchanged from the old machine/EDGE_SL902_SWTGW218AS.{c,h,_init.c}
 * into the single-file layout upstream adopted on 2026-11-23 (#906), and to
 * the machine struct of 2026-11-28 (#42dc9d0). Upstream now lists the
 * SL902-SWTGW218AS itself (SODOLA_SL902_SWTGW218AS, on PCB_SWTG018AS_V2_1_0_19030:
 * reset GPIO48, different LEDs); this file keeps sw3's tested reset pin and LEDs.
 */
#define MACHINE_CHIPSET RTL8373
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.mac_flash_offset = 0x1FC000,
	.log_to_phys_port = {1, 2, 3, 4, 5, 6, 7, 8, 9},
	// SDS0: the external RTL8224 PHY, with no reset GPIO, as in upstream's own
	// profile for this PCB (PCB_SWTG018AS_V2_1_0_19030)
	.sds_settings[0] = EPHY_RTL8224(GPIO_NA),
	// SDS1: the SFP+ cage, logical port 8
	.sds_settings[1].usage = SDS_SFP,
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO38,   // pulled low on module insert
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO_NA,     // no LOS pin wired
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS( GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1 ),
	.reset_pin = GPIO54_ACL_BIT2_EN,
	.high_leds = { .mux = LED_27 | LED_28_SYS | LED_29, .enable = LED_28_SYS | LED_29 },
	.port_led_set = { 0, 0, 0, 0, 0, 0, 0, 0, 1},
	// LED wiring matches the SWTG018AS-A V2.0 (same PCB family)
	.led_sets = {
		{   /* RJ45: First LED, yellow, second LED: green */
			LEDS_2G5 | LEDS_LINK,
			LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			0,
			0,
		}, { /* SFP set (superseded by the raw register override in the custom init) */
			LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT | LEDS_10G,
			0,
			0,
			0,
		}},
	.led_mux_custom = 1,
	.led_mux = { 0x00, 0x01, 0x04, 0x05, 0x08, // 65e0
		     0x09, 0x0c, 0x09, 0x0d, 0x10, // 65e4
		     0x11, 0x0e, 0x14, 0x11, 0x12, // 65e8
		     0x15, 0x15, 0x16, 0x18, 0x19, // 65ec
		     0x1a, 0x19, 0x1d, 0x1e, 0x1c, // 65f0
		     0x1d, 0x20, 0x21 },
};

// Same five registers, in the same order, as the old table-driven init.
MACHINE_CUSTOM_INIT(
	{ REG_SET(RTL837X_REG_LED3_0_SET1,   0x00100000UL); }
	{ REG_SET(RTL837X_REG_LED1_0_SET1,   0x01400155UL); }
	{ REG_SET(RTL837X_REG_LED1_0_SET0,   0x01740141UL); }
	{ REG_SET(RTL837X_REG_LED_GLB_IO_EN, 0x7f24977fUL); }
	{ REG_SET(RTL837X_PIN_MUX_0,         0x20db6880UL); }
)
