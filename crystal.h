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
    Shape shape = NONE;
    bool active = false;
    bool falling = false;
  public:

    bool isActive() {
      return active;
    }

    bool isFalling() {
      return falling;
    }

    void setShape(Shape newType) {
      shape = newType;
    }

    void setActive(bool newActive) {
      active = newActive;
    }

    void setFalling(bool newFalling) {
      falling = newFalling;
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

    void update() {
      if (!active) {return;}

      if (falling) {
        y++;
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