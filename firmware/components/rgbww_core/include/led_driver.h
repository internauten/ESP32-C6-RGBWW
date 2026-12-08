/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stdint.h>
#include "esp_err.h"

/**
 * Initialise the LEDC PWM timer and the five output channels (all off).
 *
 * Outputs drive low-side N-channel MOSFETs for common-anode strips,
 * so a higher duty cycle means a brighter LED.
 */
esp_err_t led_driver_init(void);

/**
 * Set one channel. @p level is 0..65535 and is scaled to the configured
 * PWM resolution.
 */
esp_err_t led_driver_set(uint8_t channel, uint16_t level);

/** Switch all channels off. */
esp_err_t led_driver_all_off(void);
