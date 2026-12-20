#ifndef CURSOR_H
#define CURSOR_H

#include "crystal.h"
#include "checkerboard.h"

extern Checkerboard checkerboard;
extern Crystal crystals[70];

class Cursor {
    private:
      uint8_t x = 43;
      uint8_t y = 15;
      Crystal* crystal1 = nullptr;
      Crystal* crystal2 = nullptr;
      Crystal* nextCrystal1;
      Crystal* nextCrystal2;
      uint8_t startDelay = 15;
      uint8_t swapDelay = 0;
      uint8_t fallDelay = 5;
      uint8_t fallDistance = 1;
      bool swapping = false;
      bool active = false;
    public:
      
      bool getActive() {
        return active;
      }

      void setActive(bool newActive) {
        active = newActive;
      }

      void setCrystals() {
        uint8_t tempShape = 0;

        crystal1 = selectCrystal();
        crystal2 = selectCrystal();
        
        if (crystal1->getShape() == crystal2->getShape()) {
          tempShape = random(1, 5);
          if (tempShape >= crystal1->getShape()) {
            tempShape++;
          }
          crystal2->setShape((Shape)tempShape);
        }
      }

      void dropCrystals() {
        crystal1 = nullptr;
        crystal2 = nullptr;
      }

      void swapCrystals() {
        Crystal* tempCrystal = nullptr;

        if (swapping) {return;}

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
          if (x > 1) {
            x -= 14;
          }
        }
        else if (chgame.repeat(RIGHT_BUTTON, 12, 3)) {
          if (x < 85) {
            x += 14;
          }
        }

        if (chgame.repeat(UP_BUTTON, 12, 3)) {
          fastDrop();
        }
        else if (chgame.repeat(DOWN_BUTTON, 1, 1)) {
          y += 4;
        }

        if (chgame.justPressed(A_BUTTON) || chgame.justPressed(B_BUTTON)) {
          swapCrystals();
        }

        fallDelay--;
        if (fallDelay <= 0) {
          y++;
          fallDelay = 10;
        }
      }

      void checkBottom() {
        uint8_t dropHeight = 127;
        uint8_t col = (x - 1) / 14;
        uint8_t row = (y - 15) / 14;
        uint8_t height1 = row;
        uint8_t height2 = row;

        if (checkerboard.getBoard(col, row + 1) != nullptr || checkerboard.getBoard(col + 1, row + 1) != nullptr) {
          dropHeight = (row+2)*14+1;
        }

        // Drop pieces at proper height
        if (y + 14 >= dropHeight && !swapping) {

          // See where crystals should fall to
          while (height1 < 7 && checkerboard.getBoard(col, height1 + 1) == nullptr) {
            height1++;
          }

          while (height2 < 7 && checkerboard.getBoard(col+1, height2 + 1) == nullptr) {
            height2++;
          }

          y = dropHeight - 14;
          crystal1->setY(y);
          crystal2->setY(y);
          crystal1->setFinalHeight(height1 * 14 + 15);
          crystal2->setFinalHeight(height2 * 14 + 15);
          crystal1->setFalling(height1 > row);
          crystal2->setFalling(height2 > row);
          active = false;
          if (crystal1->getY() == crystal1->getFinalHeight() && crystal2->getY() == crystal2->getFinalHeight()) {
            checkerboard.placeCrystal(crystal1, col, height1);
            checkerboard.placeCrystal(crystal2, col+1, height2);
            dropCrystals();
            active = true;
            x = 43;
            y = 15;
          }
          
        }
      }

      void fastDrop() {
        if (swapping || !crystal1 || !crystal2) {return;}

        uint8_t col = (x - 1) / 14;
        uint8_t row = (y - 15) / 14;

        while (row < 7 && checkerboard.getBoard(col, row + 1) == nullptr && checkerboard.getBoard(col + 1, row + 1) == nullptr) {
          row++;
        }

        y = 15 + row * 14;
      }

      void update() {
        if (!active) {
          startDelay--;
          if (startDelay <= 0) {
            active = true;
          } 
          else {
            return;
          }
        }

        moveCursor();

        if (crystal1 == nullptr || crystal2 == nullptr) {
          setCrystals();
        }
        crystal1->setX(x);
        crystal1->setY(y);
        crystal2->setX(x+14);
        crystal2->setY(y);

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

        Gfx.drawRect(x, y, 28, 14, 13);
        Gfx.drawFastVLine(x, 15, 112, 13);
        Gfx.drawFastVLine(x + 28, 15, 112, 13);
      }      
};       

#endif