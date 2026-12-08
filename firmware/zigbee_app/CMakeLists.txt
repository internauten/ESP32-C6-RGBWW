# SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.16)

# Shared code lives in ../components (rgbww_core).
set(EXTRA_COMPONENT_DIRS ${CMAKE_CURRENT_LIST_DIR}/../components)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(zigbee_app)
