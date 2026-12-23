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

#include "edgetx.h"
#include "status_led_colors.h"

// A better signal must hold this long before the color improves, so the LED
// does not flicker around an alarm threshold.
constexpr uint8_t LINK_IMPROVE_DELAY_10MS = 100;

static volatile uint16_t activeWarnings = 0;
static volatile bool booting = true;
static volatile bool poweredOff = false;
static volatile bool linkSeen = false;

void statusLedInit()
{
  ledSetColor(STATUS_LED_COLORS[STATUS_LED_BOOT]);
}

void statusLedOff()
{
  poweredOff = true;
  ledSetColor(STATUS_LED_COLORS[STATUS_LED_OFF]);
}

void statusLedWarnBegin(StatusLedState warning)
{
  activeWarnings = activeWarnings | (1 << warning);
}

void statusLedWarnEnd(StatusLedState warning)
{
  activeWarnings = activeWarnings & ~(1 << warning);
  // the startup checks always end a warning, even if none was shown
  booting = false;
}

void statusLedLinkReset()
{
  linkSeen = false;
}

// Uses the model's own alarm thresholds, but not the audio alarm logic: that
// one pauses for 10s after an alarm and can be disabled per model.
static StatusLedState getLinkState()
{
  static StatusLedState shown = STATUS_LED_LINK_OK;
  static uint8_t improveTimer = 0;

  if (!TELEMETRY_STREAMING()) {
    shown = STATUS_LED_LINK_LOST;
    return shown;
  }

  linkSeen = true;

  uint8_t rssi = TELEMETRY_RSSI();
  StatusLedState now = STATUS_LED_LINK_OK;
  if (rssi < g_model.rfAlarms.critical)
    now = STATUS_LED_LINK_CRITICAL;
  else if (rssi < g_model.rfAlarms.warning)
    now = STATUS_LED_LINK_LOW;

  if (now >= shown || shown == STATUS_LED_LINK_LOST) {
    shown = now;
    improveTimer = 0;
  } else if (++improveTimer >= LINK_IMPROVE_DELAY_10MS) {
    shown = now;
    improveTimer = 0;
  }
  return shown;
}

static StatusLedState getState()
{
  StatusLedState link = getLinkState();

  for (uint8_t w = STATUS_LED_WARN_SHUTDOWN; w >= STATUS_LED_WARN_THROTTLE; w--) {
    if (activeWarnings & (1 << w)) return (StatusLedState)w;
  }

  if (linkSeen) return link;
  return booting ? STATUS_LED_BOOT : STATUS_LED_NORMAL;
}

void statusLedUpdate()
{
  static StatusLedState shown = STATUS_LED_BOOT;

  if (poweredOff) return;

  StatusLedState state = getState();
  if (state != shown) {
    shown = state;
    ledSetColor(STATUS_LED_COLORS[state]);
  }
}
