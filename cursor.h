#ifndef CURSOR_H
#define CURSOR_H

#include "crystal.h"
#include "checkerboard.h"

extern Checkerboard checkerboard;
extern Crystal crystals[70];
extern uint8_t difficulty;

class Cursor {
    private:
      uint8_t x = 43;
      uint8_t y = 15;
      uint8_t hangTime = 60;
      Crystal* crystal1 = nullptr;
      Crystal* crystal2 = nullptr;
      Crystal* nextCrystal1 = nullptr;
      Crystal* nextCrystal2 = nullptr;
      uint8_t swapDelay = 0;
      uint8_t fallDelay = 5;
      uint8_t fallDistance = 1;
      bool swapping = false;
      bool active = true;
      bool softDropActive = false;
      bool gameStart = true;
      
    public:
      bool getActive() {
        return active;
      }

      void setActive(bool newActive) {
        active = newActive;
      }

      void setCrystals() {
        uint8_t tempShape = 0;

        crystal1 = nextCrystal1;
        crystal2 = nextCrystal2;

        nextCrystal1 = nullptr;
        nextCrystal2 = nullptr;
        
        // if (crystal1->getShape() == crystal2->getShape()) {
        //   tempShape = random(1, 5);
        //   if (tempShape >= crystal1->getShape()) {
        //     tempShape++;
        //   }
        //   crystal2->setShape((Shape)tempShape);
        // }
      }

      void dropCrystals() {
        crystal1 = nullptr;
        crystal2 = nullptr;
      }

      void swapCrystals() {
        Crystal* tempCrystal = nullptr;

        if (swapping) {return;}

        audio::sfx(SFX_SWAP);

        swapping = true;
        swapDelay = 14;

        tempCrystal = crystal1;
        crystal1 = crystal2;
        crystal2 = tempCrystal;
        tempCrystal = nullptr;
      }

      Crystal* selectCrystal() {
        for (uint8_t i = 0; i < 70; i++) {
          if (!crystals[i].isActive()) {
            crystals[i].setActive(true);
            crystals[i].setShape((Shape)random(1, 6));
            return &crystals[i];
          }
        }

        return nullptr; 
      }

      void moveCursor() {
        if (chgame.repeat(LEFT_BUTTON, 12, 3)) {
          if (x > 1 && checkerboard.getBoard(((x - 1) / 14) - 1, (y - 15 + 13) / 14) == nullptr) {
            x -= 14;
          }
        }
        else if (chgame.repeat(RIGHT_BUTTON, 12, 3)) {
          if (x < 85 && checkerboard.getBoard(((x - 1) / 14) + 2, (y - 15 + 13) / 14) == nullptr) {
            x += 14;
          }
        }

        if (chgame.justPressed(UP_BUTTON) || chgame.justPressed(DOWN_BUTTON)) {
          fastDrop();
        }
        // else if (chgame.justPressed(DOWN_BUTTON)) {
        //   hangTime = 0;
        //   softDropActive = true;
        // }

        // if (chgame.repeat(DOWN_BUTTON, 1, 1) && softDropActive) {
        //   y += 4;
        // }

        if (chgame.justPressed(A_BUTTON) || chgame.justPressed(B_BUTTON)) {
          swapCrystals();
        }

        if (fallDelay > 0) {
          fallDelay--;
        }
        if (hangTime > 0) {
          hangTime--;
        }

        if (fallDelay <= 0 && hangTime <= 0) {
          y++;
          fallDelay = 10 - difficulty;
        }
      }

      void checkBottom() {
        uint8_t dropHeight = 113;
        uint8_t col = (x - 1) / 14;
        uint8_t row = (y - 15) / 14;
        uint8_t leftColHeight = 113;
        uint8_t rightColHeight = 113;

        if (hangTime != 0) {return;}
        
        if (row >= 7 || checkerboard.getBoard(col, row+1) != nullptr || checkerboard.getBoard(col+1, row+1) != nullptr) {
          dropHeight = row * 14 + 15;
        }

        if (y >= dropHeight) {
          y = dropHeight;
          // Set where the crystals should fall
          leftColHeight = checkFinalHeight(col, row);
          rightColHeight = checkFinalHeight(col+1, row);
          crystal1->setFinalHeight(leftColHeight);
          crystal2->setFinalHeight(rightColHeight);
          crystal1->setFalling(true);
          crystal2->setFalling(true);
          // End the swap and set crystals to their final non-swapped value
          swapDelay = 0;
          swapping = false;
          crystal1->setX(x);
          crystal2->setX(x + 14);
          // Place crystals on the board and empty cursor and make pull next crystals forward
          checkerboard.placeCrystal(crystal1, col, (leftColHeight - 15) / 14);
          checkerboard.placeCrystal(crystal2, col+1, (rightColHeight - 15) / 14);
          dropCrystals();
          setCrystals();
          // Play Sound
          audio::sfx(SFX_DROP);
          // Restart cursor
          x = 43;
          y = 15;
          hangTime = 60;
          softDropActive = false;
        }
      }

      uint8_t checkFinalHeight(uint8_t curCol, uint8_t curRow) {
        for (uint8_t i = curRow; i < 7; i++) {
          if (checkerboard.getBoard(curCol, i + 1) != nullptr) {
            return i * 14 + 15;
          }
        }

        return 113;
      }

      void fastDrop() {
        if (swapping || !crystal1 || !crystal2) {return;}
        
        hangTime = 0;

        uint8_t col = (x - 1) / 14;
        uint8_t row = (y - 15) / 14;

        while (row < 7 && checkerboard.getBoard(col, row + 1) == nullptr && checkerboard.getBoard(col + 1, row + 1) == nullptr) {
          row++;
        }

        y = 15 + row * 14;
      }

      void update() {

        moveCursor();

        if (gameStart) {
          crystal1 = selectCrystal();
          crystal2 = selectCrystal();
          gameStart = false;
        }
        if (nextCrystal1 == nullptr || nextCrystal2 == nullptr) {
          nextCrystal1 = selectCrystal();
          nextCrystal2 = selectCrystal();
        }
        crystal1->setX(x);
        crystal1->setY(y);
        crystal2->setX(x+14);
        crystal2->setY(y);

        nextCrystal1->setX(100);
        nextCrystal1->setY(0);
        nextCrystal2->setX(114);
        nextCrystal2->setY(0);

        if (swapping) {
          swapDelay -= 2;
          
          crystal1->setX(crystal1->getX() + swapDelay);
          crystal2->setX(crystal2->getX() - swapDelay);

          if (swapDelay == 0) {
            swapping = false;
          }
        }

        checkBottom();
      }

      void draw() {
        if (!active) {return;}

        // Cursor
        Gfx.drawFastVLine(x, 15, 112, 4);
        Gfx.drawFastVLine(x + 27, 15, 112, 4);
        Gfx.drawRect(x, y, 28, 14, 5);
      }      
};       

#endif