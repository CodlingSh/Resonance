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
      Crystal* tempCrystal = nullptr;
      Crystal* nextCrystal1;
      Crystal* nextCrystal2;
    public:
      
      void setCrystals() {
        crystal1 = selectCrystal();
        crystal2 = selectCrystal();
      }

      void swapCrystals() {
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
        moveCursor();

        if (crystal1 == nullptr || crystal2 == nullptr) {
          setCrystals();
        }
        crystal1->setX(x);
        crystal1->setY(y);
        crystal2->setX(x+14);
        crystal2->setY(y);
      }

      void draw() {
        Gfx.drawRect(x, y, 28, 14, 13);
      }      
};       

#endif