/*
 * Copyright (C) EdgeTX
 *
 * License GPLv2: http://www.gnu.org/licenses/gpl-2.0.html
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 */

#include "edgetx.h"
#include "claude.h"

// The figure is a list of rectangles on a 14x10 grid, so one table serves
// every size: scale 1 for the splash screen, scale 3 for the goodbye screen.
struct ClaudePart {
  uint8_t x, y, w, h;
};

static const ClaudePart claudeBody[] = {
  {2, 0, 10, 8},  // body
  {3, 8, 1, 2}, {8, 8, 1, 2},   // legs, on the ground in frame 0
  {5, 8, 1, 2}, {10, 8, 1, 2},  // legs, on the ground in frame 1
};

static void drawPart(coord_t x, coord_t y, uint8_t scale, const ClaudePart& p,
                     LcdFlags att)
{
  lcdDrawFilledRect(x + p.x * scale, y + p.y * scale, p.w * scale,
                    p.h * scale, SOLID, att);
}

void drawClaude(coord_t x, coord_t y, uint8_t scale, uint8_t frame, bool wave)
{
  // Clear a border so the figure stays visible in front of the logo
  lcdDrawFilledRect(x - 1, y - 1, CLAUDE_W * scale + 2, CLAUDE_H * scale + 2,
                    SOLID, ERASE);

  for (uint8_t i = 0; i < DIM(claudeBody); i++) {
    ClaudePart part = claudeBody[i];
    // When running, one pair of legs is lifted in each frame
    if (!wave && i >= 1 && ((i - 1) / 2) != (frame & 1)) part.h = 1;
    drawPart(x, y, scale, part, FORCE);
  }

  if (wave) {
    // Saying goodbye: left arm level, right arm raised and swinging
    drawPart(x, y, scale, {0, 4, 2, 2}, FORCE);
    drawPart(x, y, scale, {12, 4, 2, 2}, FORCE);
    if (frame) {
      drawPart(x, y, scale, {13, 3, 2, 2}, FORCE);
      drawPart(x, y, scale, {14, 1, 2, 2}, FORCE);
    } else {
      drawPart(x, y, scale, {13, 0, 2, 4}, FORCE);
    }
  } else {
    // Running: both arms swing up and down, at half the speed of the legs
    uint8_t armY = (frame & 2) ? 0 : 5;
    drawPart(x, y, scale, {0, armY, 1, 3}, FORCE);
    drawPart(x, y, scale, {13, armY, 1, 3}, FORCE);
    drawPart(x, y, scale, {1, 3, 12, 3}, FORCE);
  }

  drawPart(x, y, scale, {4, 2, 1, 2}, ERASE);
  drawPart(x, y, scale, {9, 2, 1, 2}, ERASE);
}
