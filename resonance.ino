/* Resonance
* A puzzle game inspired by Puyo Puyo and Lumines
* Started Dec 13th. Needs to be completed by Jan 1 for the CHgame Crystal Jam
* By Sheldon Codling
*/

#include "globals.h"
#include "sprites.h"
#include "checkerboard.h"

Checkerboard checkerboard;

static const uint16_t palette[16] = {
    0x112, // 0  - HUD / Transparent
    0x223, // 1  - Checkerboard dark
    0x334, // 2  - Checkerboard light
    0x000, // 3  - Black
    0xAAB, // 4  - Silver / Border
    0xFFF, // 5  - White
    0xB45, // 6  - Red inactive
    0xE67, // 7  - Red powered
    0x57B, // 8  - Blue inactive
    0x69F, // 9  - Blue powered
    0x496, // 10 - Green inactive
    0x6D8, // 11 - Green powered
    0xB93, // 12 - Yellow inactive
    0xFD6, // 13 - Yellow powered
    0x85B, // 14 - Purple inactive
    0xB8E  // 15 - Purple powered
};

void setup() {
  chgame.boot();
  Gfx.begin(GFX_DIV2, GFX_12BPP);
  pal::init(palette); 
  chgame.setFrameRate(60);
  Gfx.clear(0);
  Gfx.display();
}

void loop() {
  if (!chgame.nextFrame()) {
    return;
  }

  Gfx.wait();
  chgame.pollButtons();
  Gfx.clear(0);
  checkerboard.draw();
  Gfx.displayAsync();

  Gfx.drawSprite4(SQUARE, 10, 10, 0);
  Gfx.drawSprite4(TRIANGLE, 25, 25, 0);
  Gfx.drawSprite4(CIRCLE, 40, 40, 0);
  Gfx.drawSprite4(DIAMOND, 55, 55, 0);
  Gfx.drawSprite4(RHOMBUS, 70, 70, 0);
}
