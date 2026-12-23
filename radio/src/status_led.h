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

#include <stdint.h>

// Highest priority last among warnings: a shutdown prompt can open on top of
// any other warning.
enum StatusLedState : uint8_t {
  STATUS_LED_BOOT,
  STATUS_LED_NORMAL,         // ready, no link seen yet
  STATUS_LED_WARN_THROTTLE,
  STATUS_LED_WARN_SWITCH,
  STATUS_LED_WARN_ALERT,
  STATUS_LED_WARN_SHUTDOWN,
  STATUS_LED_LINK_OK,
  STATUS_LED_LINK_LOW,
  STATUS_LED_LINK_CRITICAL,
  STATUS_LED_LINK_LOST,
  STATUS_LED_OFF,
  STATUS_LED_STATE_COUNT
};

void statusLedInit();
void statusLedOff();
void statusLedWarnBegin(StatusLedState warning);
void statusLedWarnEnd(StatusLedState warning);
void statusLedLinkReset();

// Called every 10ms, also while a blocking warning screen is shown
void statusLedUpdate();
