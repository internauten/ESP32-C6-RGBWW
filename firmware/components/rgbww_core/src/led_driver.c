/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */
#include "led_driver.h"

#include "driver/ledc.h"
#include "sdkconfig.h"

#include "rgbww_types.h"

#define PWM_TIMER LEDC_TIMER_0
#define PWM_MODE  LEDC_LOW_SPEED_MODE /* the ESP32-C6 only has low-speed mode */

static const int s_gpio[RGBWW_CHANNELS] = {
    CONFIG_RGBWW_PWM_CH0_GPIO,
    CONFIG_RGBWW_PWM_CH1_GPIO,
    CONFIG_RGBWW_PWM_CH2_GPIO,
    CONFIG_RGBWW_PWM_CH3_GPIO,
    CONFIG_RGBWW_PWM_CH4_GPIO,
};

esp_err_t led_driver_init(void)
{
    const ledc_timer_config_t timer = {
        .speed_mode      = PWM_MODE,
        .duty_resolution = (ledc_timer_bit_t)CONFIG_RGBWW_PWM_RESOLUTION_BITS,
        .timer_num       = PWM_TIMER,
        .freq_hz         = CONFIG_RGBWW_PWM_FREQ_HZ,
        .clk_cfg         = LEDC_AUTO_CLK,
    };
    esp_err_t err = ledc_timer_config(&timer);
    if (err != ESP_OK) {
        return err;
    }

    for (int ch = 0; ch < RGBWW_CHANNELS; ch++) {
        const ledc_channel_config_t cfg = {
            .gpio_num   = s_gpio[ch],
            .speed_mode = PWM_MODE,
            .channel    = (ledc_channel_t)ch,
            .intr_type  = LEDC_INTR_DISABLE,
            .timer_sel  = PWM_TIMER,
            .duty       = 0,
            .hpoint     = 0,
        };
        err = ledc_channel_config(&cfg);
        if (err != ESP_OK) {
            return err;
        }
    }
    return ESP_OK;
}

esp_err_t led_driver_set(uint8_t channel, uint16_t level)
{
    if (channel >= RGBWW_CHANNELS) {
        return ESP_ERR_INVALID_ARG;
    }
    const uint32_t max_duty = (1u << CONFIG_RGBWW_PWM_RESOLUTION_BITS) - 1;
    const uint32_t duty = ((uint32_t)level * max_duty) / UINT16_MAX;

    esp_err_t err = ledc_set_duty(PWM_MODE, (ledc_channel_t)channel, duty);
    if (err != ESP_OK) {
        return err;
    }
    return ledc_update_duty(PWM_MODE, (ledc_channel_t)channel);
}

esp_err_t led_driver_all_off(void)
{
    for (int ch = 0; ch < RGBWW_CHANNELS; ch++) {
        esp_err_t err = led_driver_set((uint8_t)ch, 0);
        if (err != ESP_OK) {
            return err;
        }
    }
    return ESP_OK;
}
