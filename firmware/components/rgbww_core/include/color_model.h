/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stdint.h>

/** Colour temperature range in mireds (153 = 6500 K cold, 500 = 2000 K warm). */
#define COLOR_MODEL_MIRED_COLD 153
#define COLOR_MODEL_MIRED_WARM 500

/**
 * Split a brightness into warm and cold white channel levels for a given
 * colour temperature (linear mix). Values outside the mired range are clamped.
 *
 * @param mired       colour temperature in mireds
 * @param brightness  overall brightness 0..65535
 * @param warm        out: level for the warm white channel
 * @param cold        out: level for the cold white channel
 */
void color_model_cct_split(uint16_t mired, uint16_t brightness,
                           uint16_t *warm, uint16_t *cold);

/* TODO: HSV/XY -> RGB conversion, gamma correction, software power limit. */
