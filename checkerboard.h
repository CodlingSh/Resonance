#ifndef CHECKERBOARD_H
#define CHECKERBOARD_H

#include "crystal.h"

class Checkerboard {
  private:
    uint8_t x = 0;
    uint8_t y = 14;
    Crystal* board[8][8] = {nullptr};
  public:
    void update() {

    }

    void placeCrystal(Crystal* currCrystal, uint8_t x, uint8_t y) {
      board[x][y] = currCrystal;
    }

    Crystal* getBoard(uint8_t x, uint8_t y) {
      if (x < 0 || x >= 8 || y < 0 || y >= 8) {
        return nullptr;
      }

      return board[x][y];
    }

    void eraseBoard() {
      for (uint8_t x = 0; x < 8; x++) {
        for (uint8_t y = 0; y < 8; y++) {
          board[x][y] = nullptr;
        }
      }
    }

    void eraseCrystal(uint8_t x, uint8_t y) {
      board[x][y] = nullptr;
    }

    bool isPoweredAt(int16_t x, int16_t y) {
      Crystal* crystal = getBoard(x, y);

      return crystal != nullptr && crystal->isPowered();
    }

    bool hasPoweredCrystals(uint8_t col) {
      if (col >= 8) return false;
      
      for (uint8_t y = 0; y < 8; y++) {
        if (isPoweredAt(col, y)) {
          return true;
        }
      }
    
      return false;
    }

    void draw() {
      bool isLightTile = false;

      // Draw tiles
      for (uint8_t boardX = 1+x; boardX < x+113; boardX += 14) {
        for (uint8_t boardY = 1+y; boardY < y+113; boardY += 14) {
          Gfx.fillRect(boardX, boardY, 14, 14, 1 + isLightTile);
          isLightTile = !isLightTile;
        }
        isLightTile = !isLightTile;
      }
      
      // Draw borders
      Gfx.drawFastVLine(x, y, 114, 4);
      Gfx.drawFastVLine(x+113, y, 114, 4);
      Gfx.drawFastHLine(x+1, y, 127, 4);
      Gfx.drawFastHLine(x+1, y+113, 112, 4);
      // Draw HUD for next crystals
      Gfx.drawSprite4(NEXT, 70, 0, 0);
    }
};

#endif