/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */

/*
 * Zigbee application image (ota_1).
 */

#include "esp_log.h"

#include "boot_select.h"
#include "dip_switch.h"
#include "led_driver.h"
#include "mode_manager.h"

static const char *TAG = "zigbee_app";

void app_main(void)
{
    dip_settings_t dip;
    ESP_ERROR_CHECK(dip_switch_read(&dip));

    /* DIP switch asks for Matter: switch image and restart. */
    boot_select_ensure(dip_switch_image_for(dip.protocol));

    ESP_ERROR_CHECK(led_driver_init());
    ESP_LOGI(TAG, "mode %d, channel mask 0x%x", (int)dip.mode,
             mode_manager_channel_mask(dip.mode));

    /*
     * TODO: esp-zigbee-sdk
     *  - register a Zigbee HA colour dimmable light endpoint depending on dip.mode
     *  - map On/Off, Level and Color Control clusters to led_driver_set()
     */
}
