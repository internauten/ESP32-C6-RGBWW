/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */
#include "dip_switch.h"

#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "sdkconfig.h"

#define DIP_COUNT 5

static const int s_gpio[DIP_COUNT] = {
    CONFIG_RGBWW_DIP1_GPIO,
    CONFIG_RGBWW_DIP2_GPIO,
    CONFIG_RGBWW_DIP3_GPIO,
    CONFIG_RGBWW_DIP4_GPIO,
    CONFIG_RGBWW_DIP5_GPIO,
};

esp_err_t dip_switch_read(dip_settings_t *out)
{
    if (out == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    for (int i = 0; i < DIP_COUNT; i++) {
        const gpio_config_t cfg = {
            .pin_bit_mask = 1ULL << s_gpio[i],
            .mode         = GPIO_MODE_INPUT,
            .pull_up_en   = GPIO_PULLUP_ENABLE,
            .pull_down_en = GPIO_PULLDOWN_DISABLE,
            .intr_type    = GPIO_INTR_DISABLE,
        };
        esp_err_t err = gpio_config(&cfg);
        if (err != ESP_OK) {
            return err;
        }
    }
    esp_rom_delay_us(100); /* let the pull-ups settle */

    unsigned bits = 0;
    for (int i = 0; i < DIP_COUNT; i++) {
        if (gpio_get_level(s_gpio[i]) == 0) { /* closed = low */
            bits |= 1u << i;
        }
    }

    const unsigned proto = bits & 0x3;
    const unsigned mode  = (bits >> 2) & 0x7;

    switch (proto) {
    case 1:  out->protocol = RGBWW_PROTO_MATTER_THREAD; break;
    case 2:  out->protocol = RGBWW_PROTO_ZIGBEE;        break;
    default: out->protocol = RGBWW_PROTO_MATTER_WIFI;   break;
    }
    out->mode = (mode < RGBWW_MODE_COUNT) ? (rgbww_mode_t)mode : RGBWW_MODE_SOFTWARE;
    return ESP_OK;
}

rgbww_image_t dip_switch_image_for(rgbww_protocol_t protocol)
{
    return (protocol == RGBWW_PROTO_ZIGBEE) ? RGBWW_IMAGE_ZIGBEE : RGBWW_IMAGE_MATTER;
}
