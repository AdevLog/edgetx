/*
 * Copyright (C) EdgeTX
 *
 * Based on code named
 *   opentx - https://github.com/opentx/opentx
 *   th9x - http://code.google.com/p/th9x
 *   er9x - http://code.google.com/p/er9x
 *   gruvin9x - http://code.google.com/p/gruvin9x
 *
 * License GPLv2: http://www.gnu.org/licenses/gpl-2.0.html
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#pragma once

#include "status_led.h"

// The only place to edit to change colors. The Pocket LED channels are on/off,
// so each of R, G and B must be 00 or FF.
constexpr uint32_t STATUS_LED_COLORS[] = {
  0x0000FF,  // STATUS_LED_BOOT           blue
  0xFFFFFF,  // STATUS_LED_NORMAL         white
  0xFF0000,  // STATUS_LED_WARN_THROTTLE  red
  0x00FF00,  // STATUS_LED_WARN_SWITCH    green
  0xFF00FF,  // STATUS_LED_WARN_ALERT     magenta
  0x00FFFF,  // STATUS_LED_WARN_SHUTDOWN  cyan
  0xFFFF00,  // STATUS_LED_LINK_OK        yellow
  0x00FFFF,  // STATUS_LED_LINK_LOW       cyan
  0xFF0000,  // STATUS_LED_LINK_CRITICAL  red
  0xFF00FF,  // STATUS_LED_LINK_LOST      magenta
  0x000000,  // STATUS_LED_OFF            dark
};

static_assert(sizeof(STATUS_LED_COLORS) / sizeof(STATUS_LED_COLORS[0]) ==
                  STATUS_LED_STATE_COUNT,
              "one color per state");
