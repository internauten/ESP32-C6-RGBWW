/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include "esp_err.h"
#include "rgbww_types.h"

/**
 * DIP switch coding (switch closed = 1):
 *
 *   DIP1..DIP2 = protocol   00 Matter over Wi-Fi
 *                           01 Matter over Thread
 *                           10 Zigbee
 *                           11 reserved (treated as Matter over Wi-Fi)
 *
 *   DIP3..DIP5 = LED mode   000 software (set via radio / NVS)
 *                           001 RGB
 *                           010 RGBW
 *                           011 RGB+CCT
 *                           100 single colour
 *                           101 CCT
 *                           110, 111 reserved (treated as software)
 *
 * DIP1 and DIP3 are the least significant bits of their groups.
 */
typedef struct {
    rgbww_protocol_t protocol;
    rgbww_mode_t     mode;
} dip_settings_t;

/** Read the DIP switch. Configures the pins as inputs with pull-ups. */
esp_err_t dip_switch_read(dip_settings_t *out);

/** The application image that implements the given protocol. */
rgbww_image_t dip_switch_image_for(rgbww_protocol_t protocol);
