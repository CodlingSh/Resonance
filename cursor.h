#ifndef CURSOR_H
#define CURSOR_H

#include "crystal.h"

extern Crystal crystals[64];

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
        for (uint8_t i = 0; i < 64; i++) {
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
          if (y > 15) {
            y -= 14;
          }
        }
        else if (chgame.repeat(DOWN_BUTTON, 12, 3)) {
          if (y < 111) {
            y += 14;
          }
        }

        if (chgame.justPressed(A_BUTTON) || chgame.justPressed(B_BUTTON)) {
          swapCrystals();
        }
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
          crystal1->setX(crystal1->getX() + swapDelay);
          crystal2->setX(crystal2->getX() - swapDelay);

          swapDelay -= 2;

          if (swapDelay == 0) {
            swapping = false;
          }
        }
      }

      void draw() {
        if (!active) {return;}
        Gfx.drawRect(x, y, 28, 14, 13);
      }      
};       

#endif