# SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
# SPDX-License-Identifier: MIT

idf_component_register(
    SRCS
        "src/led_driver.c"
        "src/color_model.c"
        "src/dip_switch.c"
        "src/mode_manager.c"
        "src/boot_select.c"
    INCLUDE_DIRS "include"
    PRIV_REQUIRES driver app_update esp_system log
)
