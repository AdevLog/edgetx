#pragma once

#include "lcd.h"

#define CLAUDE_W 14
#define CLAUDE_H 10

// One frame every 200 ms (5 frames per second)
#define SPLASH_FRAME_10MS 20
// Time to cross the screen: 1.8 s
#define SPLASH_RUN_10MS 180

void drawClaude(coord_t x, coord_t y, uint8_t scale, uint8_t frame, bool wave);
void drawSplashFrame(uint32_t elapsed10ms);
void drawGoodbyeFrame(uint8_t frame);
