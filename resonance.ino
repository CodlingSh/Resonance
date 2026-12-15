/* Resonance
* A puzzle game inspired by Puyo Puyo and Lumines
* Started Dec 13th. Needs to be completed by Jan 1 for the CHgame Crystal Jam
* By Sheldon Codling
*/

#include "globals.h"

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

uint8_t gameState = 0;

void setup() {
  chgame.boot();
  Gfx.begin(GFX_DIV2, GFX_12BPP);
  pal::init(palette); 
  chgame.setFrameRate(60);
  Gfx.clear(0);
  Gfx.display();
  

  // Testing crystal rendering
  for (uint8_t i = 0; i < 5; i++) {
    crystals[i].setShape((Shape)random(1, 6));
    crystals[i].setActive(true);
    crystals[i].setFalling(true);
    crystals[i].setX(random(1, 100));
    crystals[i].setY(0);
  }
}

void loop() {
  if (!chgame.nextFrame()) {
    return;
  }

  Gfx.wait();
  chgame.pollButtons();
  
  
  switch(gameState) {

    case 0: // Title screen
      Gfx.clear(2);
      text35x2(29, 57, "RESONANCE", 5);
      text35(10, 120, "THIS IS A TEST TITLE SCREEN", 4);

      if (chgame.pressed(A_BUTTON) || chgame.pressed(B_BUTTON)) {
        randomSeed(micros());
        gameState = 1;
      }
      break;

    case 1: // main game
      Gfx.clear(0);
      checkerboard.draw();

      for (uint8_t i = 0; i < 5; i++) {
        crystals[i].draw();
        crystals[i].update();
      }
      break;

  }

  Gfx.displayAsync();
}
