/* Resonance
* A puzzle game inspired by Puyo Puyo and Lumines
* Started Dec 13th. Needs to be completed by Jan 1 for the CHgame Crystal Jam
* By Sheldon Codling
*/

#include "globals.h"
#include "score.h"

bool gameOver = false;

// FOR CPU MONITORING
uint32_t frameStart = 0;
uint32_t frameTime = 0;

uint16_t cpuLoad = 0;
uint16_t cpuMax = 0;

constexpr uint32_t FRAME_BUDGET = 1000000 / 60;

static const uint16_t palette[16] = {
    0x112, // 0  - HUD / Transparent
    0x223, // 1  - Checkerboard dark
    0x334, // 2  - Checkerboard light
    0x000, // 3  - Black
    0xAAB, // 4  - Silver / default border
    0xFFF, // 5  - White
    0xB45, // 6  - Red dark
    0xE67, // 7  - Red light
    0x57B, // 8  - Blue dark
    0x69F, // 9  - Blue light
    0x496, // 10 - Green dark
    0x6D8, // 11 - Green light
    0xB93, // 12 - Yellow dark
    0xFD6, // 13 - Yellow light
    0x85B, // 14 - Purple dark
    0xB8E  // 15 - Purple light
};

uint8_t gameState = 0;
uint8_t gameOverTimer = 60;
Crystal* activeCrystals[70] = {nullptr};
Crystal* crystalsToDestroy[70] = {nullptr};
bool sweepProcessed = false;
uint8_t activeCrystalCount = 0;
uint8_t globalRadius = 3;
Score score;
bool crystalsDestroyed = false;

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
  frameStart = micros();
  chgame.pollButtons();
  
  
  switch(gameState) {

    case 0: // Title screen
      Gfx.clear(2);
      drawTitleScreenDiamond(0, 0);
      text35x2(29, 57, "RESONANCE", 5);
      text35(10, 120, "THIS IS A TEST TITLE SCREEN", 4);

      if (chgame.justPressed(A_BUTTON) || chgame.justPressed(B_BUTTON)) {
        randomSeed(micros());
        initGame();
        gameState = 1;
      }
      break;

    case 1: // main game
      Gfx.clear(0);
      
      checkerboard.draw();
      if (!gameOver) {cursor.update();}

      for (uint8_t i = 0; i < 70; i++) {
        if (crystals[i].isActive()) {
          crystals[i].update();
          crystals[i].draw();

          if (!crystals[i].isSettled() && crystals[i].getY() >= crystals[i].getFinalHeight() && crystals[i].isFalling()) {
            // crystals[i].setY(crystals[i].getFinalHeight());
            crystals[i].setSettled(true);
            crystals[i].setFalling(false);
            // checkerboard.placeCrystal(&crystals[i], (crystals[i].getX() - 1) / 14, (crystals[i].getFinalHeight() - 15) / 14);
          }
        }
      }

      if (!gameOver) {
        cursor.draw();
        beam.update();
        beam.draw();
      }

      score.draw();

      powerCrystals();
      destroyCrystals();

      if (checkerboard.getBoard(3, 0) != nullptr) {
        gameOver = true;
      }

      if (gameOver) { // Make crystals fall in cool patterns
        for (uint8_t x = 0; x < 8; x++) {
          for (uint8_t y = 0; y < 8; y++) {
            Crystal* curCrys = checkerboard.getBoard(x, y);
            curCrys->setPermaDrop(true);
          }
        }

        if (gameOverTimer >= 0) {gameOverTimer--;}
      }

      if (gameOverTimer <= 0) {
        gameState = 7;
      }

      // monitorCPU();
      
      break;

    case 7: // game over
      Gfx.clear(6);
      text35x2(29, 57, "GAME OVER", 5);
      text35(1, 120, "THIS IS A TEST GAME OVER SCREEN", 4);

      if (chgame.justPressed(A_BUTTON) || chgame.justPressed(B_BUTTON)) {
        gameState = 0;
      }
      break;
  }

  Gfx.displayAsync();
}

void initGame() {
  checkerboard.eraseBoard();
  gameOver = false;
  gameOverTimer = 60;

  for (uint8_t i = 0; i < 70; i++) {
    crystals[i] = Crystal{};
  }

  cursor = Cursor{};
  beam.shuffleColors();
  score = Score{};
  score.setCombo(1);
  crystalsDestroyed = false;
  sweepProcessed = false;
  activeCrystalCount = 0;
}

void powerCrystals() {
  if (!beam.isActive()) {return;}

  // Power crystals when hit by beam. Only check 1 per 14 pixels
  for (uint8_t i = 0; i < 8; i++) {
    Crystal* curCrys = checkerboard.getBoard(beam.getCol(), i);
        
    if (!curCrys->isPowered()) {
      if (
        (beam.getCurColor() == 15 && curCrys->getShape() == SQUARE) ||
        (beam.getCurColor() == 13 && curCrys->getShape() == TRIANGLE) ||
        (beam.getCurColor() == 11 && curCrys->getShape() == CIRCLE) ||
        (beam.getCurColor() == 9 && curCrys->getShape() == DIAMOND) ||
        (beam.getCurColor() == 7 && curCrys->getShape() == RHOMBUS)
      ) {
        curCrys->setPowered(true);
        activeCrystals[activeCrystalCount] = curCrys;
        activeCrystalCount++;
      }
    }
  }

  // Draw radius in the center of the crystal
  for (uint8_t i = 0; i < activeCrystalCount; i++) {
    if (activeCrystals[i] != nullptr) {
      Gfx.drawCircle(activeCrystals[i]->getX() + 6, activeCrystals[i]->getY() + 6, globalRadius / 3, beam.getCurColor());
    }
  }

  globalRadius++;
  if (globalRadius > 30) {
    globalRadius = 3;
  }
}

void destroyCrystals() {
  Crystal* curCrys = nullptr;
  Crystal* newCrys = nullptr;

  for (uint8_t i = 0; i < activeCrystalCount; i++) {
    curCrys = activeCrystals[i];
    uint8_t curCrysX = (curCrys->getX() - 1) / 14;
    uint8_t curCrysY = (curCrys->getY() - 15) / 14;

    if (
      checkerboard.isPoweredAt(curCrysX - 1, curCrysY) ||
      checkerboard.isPoweredAt(curCrysX, curCrysY - 1) ||
      checkerboard.isPoweredAt(curCrysX + 1, curCrysY) ||
      checkerboard.isPoweredAt(curCrysX, curCrysY + 1)
    ) {
      curCrys->setToBeDestroyed(true);
    }
  }

  // When beam makes it to the end
  if (beam.getX() < 112) {
    sweepProcessed = false;
  }

  if (beam.getX() >= 112 && !sweepProcessed) {
    sweepProcessed = true;
    crystalsDestroyed = false;

    // Destroy matching crystals and depower survivors
    for (uint8_t i = 0; i < activeCrystalCount; i++) {
      curCrys = activeCrystals[i];

      if (curCrys->isToBeDestroyed()) {
        uint8_t x = (curCrys->getX() - 1) / 14;
        uint8_t y = (curCrys->getY() - 15) / 14;

        checkerboard.eraseCrystal(x, y);
        curCrys->destroyCrystal();
        score.incScore(score.getCombo());
        crystalsDestroyed = true;
      }
      else {
        curCrys->setPowered(false);
      }

      activeCrystals[i] = nullptr;
    }

    activeCrystalCount = 0;

    // Update combo multiplier
    if (crystalsDestroyed) {
      if (score.getCombo() < 9) {
        score.setCombo(score.getCombo() + 1);
      }
    }
    else {
      score.setCombo(1);
    }

    // Apply gravity
    for (uint8_t x = 0; x < 8; x++) {
      uint8_t emptySpaces = 0;

      for (int8_t y = 7; y >= 0; y--) {
        curCrys = checkerboard.getBoard(x, y);

        if (curCrys == nullptr) {
          emptySpaces++;
          continue;
        }

        if (emptySpaces > 0) {
          checkerboard.eraseCrystal(x, y);
          checkerboard.placeCrystal(curCrys, x, y + emptySpaces);

          curCrys->setFinalHeight(15 + (y + emptySpaces) * 14);
          curCrys->setFalling(true);
          curCrys->setSettled(false);
        }
      }
    }
  }


  // Remove remaining crystals and depower crystals once beam crosses screen
  if (beam.getX() >= 112) {
    for (uint8_t i = 0; i < activeCrystalCount; i++) {
      if (activeCrystals[i] != nullptr) {
        activeCrystals[i]->setPowered(false);
        activeCrystals[i] = nullptr;
      }
    }
    activeCrystalCount = 0;
  }
}

void drawTitleScreenDiamond(uint8_t x, uint8_t y) {
  for (int8_t i = 0; i < 31; i++) {
    int8_t gapLength = abs(15 - i);
    int8_t lineLength = 31 - (gapLength * 2);

    Gfx.drawFastHLine(x + gapLength, y + i, lineLength, 1);
  }
}

void monitorCPU() {
  frameTime = micros() - frameStart;
  cpuLoad = (frameTime * 100UL) / FRAME_BUDGET;

  if (cpuLoad > cpuMax) {
    cpuMax = cpuLoad;
  }

  char buffer[32];

  char* p = fmtStr(buffer, "CPU: ");
  p = fmtInt(p, cpuLoad);
  p = fmtStr(p, "% MAX: ");
  p = fmtInt(p, beam.getCol());
  fmtStr(p, "%");

  Gfx.fillRect(0, 0, 128, 7, 0);
  text35(0, 0, buffer, 5);
}