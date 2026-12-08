/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */
#pragma once

/** Number of PWM output channels. */
#define RGBWW_CHANNELS 5

/**
 * Fixed channel assignment on the board:
 *   0 = R, 1 = G, 2 = B, 3 = W (warm white), 4 = C (cold white)
 */
enum {
    RGBWW_CH_R = 0,
    RGBWW_CH_G = 1,
    RGBWW_CH_B = 2,
    RGBWW_CH_W = 3,
    RGBWW_CH_C = 4,
};

/** LED strip type. RGBWW_MODE_SOFTWARE means: use the mode set via radio (NVS). */
typedef enum {
    RGBWW_MODE_SOFTWARE = 0,
    RGBWW_MODE_RGB,      /* ch 0..2 */
    RGBWW_MODE_RGBW,     /* ch 0..3 */
    RGBWW_MODE_RGB_CCT,  /* ch 0..4 */
    RGBWW_MODE_SINGLE,   /* ch 0 */
    RGBWW_MODE_CCT,      /* ch 3 (warm) + ch 4 (cold) */
    RGBWW_MODE_COUNT
} rgbww_mode_t;

/** Radio protocol selected via DIP switch. */
typedef enum {
    RGBWW_PROTO_MATTER_WIFI = 0,
    RGBWW_PROTO_MATTER_THREAD,
    RGBWW_PROTO_ZIGBEE,
} rgbww_protocol_t;

/** Application image that implements a protocol. */
typedef enum {
    RGBWW_IMAGE_MATTER,  /* OTA partition ota_0 */
    RGBWW_IMAGE_ZIGBEE,  /* OTA partition ota_1 */
} rgbww_image_t;
