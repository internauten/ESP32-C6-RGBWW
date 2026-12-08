/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */
#include "boot_select.h"

#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_partition.h"
#include "esp_system.h"

static const char *TAG = "boot_select";

esp_err_t boot_select_ensure(rgbww_image_t wanted)
{
    const esp_partition_subtype_t subtype =
        (wanted == RGBWW_IMAGE_ZIGBEE) ? ESP_PARTITION_SUBTYPE_APP_OTA_1
                                       : ESP_PARTITION_SUBTYPE_APP_OTA_0;

    const esp_partition_t *running = esp_ota_get_running_partition();
    if (running != NULL && running->subtype == subtype) {
        return ESP_OK;
    }

    const esp_partition_t *target =
        esp_partition_find_first(ESP_PARTITION_TYPE_APP, subtype, NULL);
    if (target == NULL) {
        ESP_LOGE(TAG, "target partition not found");
        return ESP_ERR_NOT_FOUND;
    }

    esp_err_t err = esp_ota_set_boot_partition(target);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "cannot select '%s': %s", target->label, esp_err_to_name(err));
        return err;
    }

    ESP_LOGI(TAG, "switching to '%s'", target->label);
    esp_restart();
    return ESP_OK; /* not reached */
}
