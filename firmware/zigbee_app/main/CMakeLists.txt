# SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
# SPDX-License-Identifier: MIT

idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES rgbww_core esp_timer log
)
