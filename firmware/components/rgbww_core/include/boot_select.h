/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include "esp_err.h"
#include "rgbww_types.h"

/**
 * Make sure the image for @p wanted is the one that boots.
 *
 * - If the running partition already is the wanted image: returns ESP_OK.
 * - Otherwise sets the boot partition to the wanted image and restarts
 *   (this call then does not return).
 * - If the wanted image is not flashed or invalid, returns an error and the
 *   caller keeps running its own image.
 *
 * Both the loader (factory partition, runs on first boot) and the two
 * application images call this at startup. The applications need to do so
 * because once an OTA partition is selected, the bootloader starts it
 * directly and the loader no longer runs.
 *
 * Mapping: RGBWW_IMAGE_MATTER -> ota_0, RGBWW_IMAGE_ZIGBEE -> ota_1.
 */
esp_err_t boot_select_ensure(rgbww_image_t wanted);
