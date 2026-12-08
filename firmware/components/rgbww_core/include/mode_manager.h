/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stdbool.h>
#include "rgbww_types.h"

/** Bit mask of the channels (bit n = channel n) that are used in a mode. */
unsigned mode_manager_channel_mask(rgbww_mode_t mode);

/** True if @p channel is driven in @p mode. */
bool mode_manager_channel_used(rgbww_mode_t mode, unsigned channel);

/* TODO: resolve RGBWW_MODE_SOFTWARE from NVS, persist mode set via radio. */
