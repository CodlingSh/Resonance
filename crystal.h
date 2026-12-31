#ifndef CRYSTAL_H
#define CRYSTAL_H

enum Shape {
  NONE,
  SQUARE, // Purple - 15
  TRIANGLE, // Yellow - 13
  CIRCLE, // Green - 11
  DIAMOND, // Blue - 9
  RHOMBUS // Red - 7
};

class Crystal {
  private:
    uint8_t x = 222;
    uint8_t y = 222;
    uint8_t finalHeight = 0;
    Shape shape = NONE;
    bool active = false;
    bool falling = false;
    bool settled = false;
    bool permaDrop = false;
    bool powered = false;
    bool toBeDestroyed = false;
    const uint8_t* currSpr = nullptr;

  public:

    bool isActive() {
      return active;
    }

    bool isFalling() {
      return falling;
    }

    bool isSettled() {
      return settled;
    }

    bool isPowered() {
      return powered;
    }

    void setShape(Shape newType) {
      shape = newType;
    }

    void setFinalHeight(uint8_t newHeight) {
      finalHeight = newHeight;
    }

    void setActive(bool newActive) {
      active = newActive;
    }

    void setFalling(bool newFalling) {
      falling = newFalling;
    }

    void setPermaDrop(bool newPermaDrop) {
      permaDrop = newPermaDrop;
    }

    void setSettled(bool newSettled) {
      settled = newSettled;
    }

    void setPowered(bool newPowered) {
      if (newPowered && !powered) {
        switch (shape) {
          case SQUARE:
            audio::sfx(SFX_POWER_PURPLE);
            break;
          case TRIANGLE:
            audio::sfx(SFX_POWER_YELLOW);
            break;
          case CIRCLE:
            audio::sfx(SFX_POWER_GREEN);
            break;
          case DIAMOND:
            audio::sfx(SFX_POWER_BLUE);
            break;
          case RHOMBUS:
            audio::sfx(SFX_POWER_RED);
            break;
          case NONE:
            break;
        }
      }

      powered = newPowered;
    }

    void setToBeDestroyed(bool newToBeDestroyed) {
      toBeDestroyed = newToBeDestroyed;
    }

    void setX(uint8_t newX) {
      x = newX;
    }

    void setY(uint8_t newY) {
      y = newY;
    }

    uint8_t getX() {
      return x;
    }

    uint8_t getY() {
      return y;
    }

    Shape getShape() {
      return shape;
    }

    uint8_t getFinalHeight() {
      return finalHeight;
    }

    bool isToBeDestroyed() {
      return toBeDestroyed;
    }

    void destroyCrystal() {
      *this = Crystal{};
    }

    void update() {
      if (!active && !falling) {return;}

      if (falling) {
        y += 4;

        if (y >= finalHeight) {
          falling = false;
          settled = true;
          y = finalHeight;
        }
      }

      if (permaDrop) {
        y += 4;

        if (y >= 130) {
          *this = Crystal{};
        }
      }
    }

    void draw() {
      if (shape == NONE || !active) {
        return;
      }

      switch(shape) {
        case SQUARE:
          if (powered) {
            currSpr = SQUARESPRPOWERED;
          }
          else {
            currSpr = SQUARESPR;
          }
          break;
        case CIRCLE:
          if (powered) {
            currSpr = CIRCLESPRPOWERED;
          }
          else {
            currSpr = CIRCLESPR;
          }
          break;
        case DIAMOND:
          if (powered) {
            currSpr = DIAMONDSPRPOWERED;
          }
          else {
            currSpr = DIAMONDSPR;
          }
          break;
        case RHOMBUS:
          if (powered) {
            currSpr = RHOMBUSSPRPOWERED;
          }
          else {
            currSpr = RHOMBUSSPR;
          }
          break;
        case TRIANGLE:
          if (powered) {
            currSpr = TRIANGLESPRPOWERED;
          }
          else {
            currSpr = TRIANGLESPR;
          }
          break;
      }

      Gfx.drawSprite4(currSpr, x, y, 0);
    }
};

#endif