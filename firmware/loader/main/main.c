/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */

/*
 * Loader (factory partition).
 *
 * Reads the DIP switch and starts the application image for the selected
 * protocol. It runs on first boot (empty otadata) and as a fallback.
 * Afterwards the application images check the DIP switch themselves, see
 * boot_select.h.
 */

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "boot_select.h"
#include "dip_switch.h"

static const char *TAG = "loader";

void app_main(void)
{
    dip_settings_t dip;
    if (dip_switch_read(&dip) != ESP_OK) {
        ESP_LOGE(TAG, "cannot read DIP switch");
        dip.protocol = RGBWW_PROTO_MATTER_WIFI;
    }
    ESP_LOGI(TAG, "protocol %d, mode %d", (int)dip.protocol, (int)dip.mode);

    /* Restarts into the selected image; only returns on error. */
    esp_err_t err = boot_select_ensure(dip_switch_image_for(dip.protocol));
    ESP_LOGE(TAG, "cannot start application image: %s", esp_err_to_name(err));

    /* No image available: retry periodically (e.g. after flashing one). */
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(5000));
        boot_select_ensure(dip_switch_image_for(dip.protocol));
    }
}
