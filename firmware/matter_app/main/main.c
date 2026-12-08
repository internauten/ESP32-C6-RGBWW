/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */

/*
 * Matter application image (ota_0): Matter over Wi-Fi or Thread.
 */

#include "esp_log.h"

#include "boot_select.h"
#include "dip_switch.h"
#include "led_driver.h"
#include "mode_manager.h"

static const char *TAG = "matter_app";

void app_main(void)
{
    dip_settings_t dip;
    ESP_ERROR_CHECK(dip_switch_read(&dip));

    /* DIP switch asks for Zigbee: switch image and restart. */
    boot_select_ensure(dip_switch_image_for(dip.protocol));

    ESP_ERROR_CHECK(led_driver_init());
    ESP_LOGI(TAG, "protocol %d, mode %d, channel mask 0x%x", (int)dip.protocol,
             (int)dip.mode, mode_manager_channel_mask(dip.mode));

    /*
     * TODO: esp-matter
     *  - create node and endpoints depending on dip.mode
     *      RGB / RGBW / RGB+CCT -> Extended Color Light
     *      CCT                  -> Color Temperature Light
     *      single colour        -> Dimmable Light
     *  - start Matter over Wi-Fi or Thread depending on dip.protocol
     *  - map attribute updates to led_driver_set()
     */
}
