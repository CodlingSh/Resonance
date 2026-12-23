#ifndef CRYSTAL_H
#define CRYSTAL_H

enum Shape {
  NONE,
  SQUARE,
  TRIANGLE,
  CIRCLE,
  DIAMOND,
  RHOMBUS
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
    uint8_t acc = 20;
    uint8_t maxVel = 800;
    uint8_t vel = 0;
    bool permaDrop = false;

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

    void update() {
      if (!active && !falling) {return;}

      if (falling) {
        y += 4;

        if (y >= finalHeight) {
          falling = false;
          y = finalHeight;
        }
      }

      if (permaDrop) {
        y += 4;

        if (y >= 140) {
          active = false;
          shape = NONE;
          x = 222;
          y = 222;
          permaDrop = false;
          finalHeight = 0;
        }
      }
    }

    void draw() {
      if (shape == NONE || !active) {
        return;
      }

      switch(shape) {
        case SQUARE:
          Gfx.drawSprite4(SQUARESPR, x, y, 0);
          break;
        case TRIANGLE:
          Gfx.drawSprite4(TRIANGLESPR, x, y, 0);
          break;
        case CIRCLE:
          Gfx.drawSprite4(CIRCLESPR, x, y, 0);
          break;
        case DIAMOND:
          Gfx.drawSprite4(DIAMONDSPR, x, y, 0);
          break;
        case RHOMBUS:
          Gfx.drawSprite4(RHOMBUSSPR, x, y, 0);
          break;
      }
      
    }
};

#endif