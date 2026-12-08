/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */
#include "mode_manager.h"

#define BIT_(n) (1u << (n))

unsigned mode_manager_channel_mask(rgbww_mode_t mode)
{
    switch (mode) {
    case RGBWW_MODE_RGB:
        return BIT_(RGBWW_CH_R) | BIT_(RGBWW_CH_G) | BIT_(RGBWW_CH_B);
    case RGBWW_MODE_RGBW:
        return BIT_(RGBWW_CH_R) | BIT_(RGBWW_CH_G) | BIT_(RGBWW_CH_B) | BIT_(RGBWW_CH_W);
    case RGBWW_MODE_RGB_CCT:
        return BIT_(RGBWW_CH_R) | BIT_(RGBWW_CH_G) | BIT_(RGBWW_CH_B) |
               BIT_(RGBWW_CH_W) | BIT_(RGBWW_CH_C);
    case RGBWW_MODE_SINGLE:
        return BIT_(RGBWW_CH_R);
    case RGBWW_MODE_CCT:
        return BIT_(RGBWW_CH_W) | BIT_(RGBWW_CH_C);
    default:
        return 0;
    }
}

bool mode_manager_channel_used(rgbww_mode_t mode, unsigned channel)
{
    return (mode_manager_channel_mask(mode) & BIT_(channel)) != 0;
}
