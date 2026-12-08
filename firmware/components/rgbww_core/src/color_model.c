/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */
#include "color_model.h"

void color_model_cct_split(uint16_t mired, uint16_t brightness,
                           uint16_t *warm, uint16_t *cold)
{
    if (mired < COLOR_MODEL_MIRED_COLD) {
        mired = COLOR_MODEL_MIRED_COLD;
    }
    if (mired > COLOR_MODEL_MIRED_WARM) {
        mired = COLOR_MODEL_MIRED_WARM;
    }

    const uint32_t span = COLOR_MODEL_MIRED_WARM - COLOR_MODEL_MIRED_COLD;
    const uint32_t pos  = mired - COLOR_MODEL_MIRED_COLD; /* 0 = cold, span = warm */

    *warm = (uint16_t)(((uint32_t)brightness * pos) / span);
    *cold = (uint16_t)(((uint32_t)brightness * (span - pos)) / span);
}
