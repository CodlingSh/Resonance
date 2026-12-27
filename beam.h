#ifndef BEAM_H
#define BEAM_H

class Beam {
  private:
    bool active = false;
    uint8_t x = 1;
    uint8_t colors[4] = {15, 11, 9, 7};
    uint8_t colorIndex = 3;
    uint8_t restartDelay = 136;
  public:

    uint8_t getX() {
      return x / 2;
    }

    uint8_t getCol() {
      return (getX() - 1) / 14;
    }

    uint8_t getCurColor() {
      return colors[colorIndex];
    }

    bool isActive() {
      return active;
    }

    void trackBeam() {
      if (active) {
        x++;

        if (x > 224) {
          // x = 2;
          active = false;
        }
      }
      else if (!active) {
        restartDelay--;

        if (restartDelay <= 0) {
          restartDelay = 76;
          active = true;
          x = 2;
          colorIndex = (colorIndex + 1) % 4;
        }
      }
    }

    void shuffleColors() {
      uint8_t tempColor = 0;
      uint8_t j = 0;

      for (uint8_t i = 0; i < 4; i++) {
        j = random(i, 4);

        tempColor = colors[i];
        colors[i] = colors[j];
        colors[j] = tempColor;
      }
    }

    void update() {
      trackBeam();
    }

    void draw() {
      // Draw beam
      if (active) {Gfx.drawFastVLine(getX(), 14, 127, colors[colorIndex]);}
      // Draw symbols for the upcoming colors.
      Gfx.fillRect(115, 16, 12, 12, colors[0]);
      Gfx.fillRect(115, 30, 12, 12, colors[1]);
      Gfx.fillRect(115, 44, 12, 12, colors[2]);
      Gfx.fillRect(115, 58, 12, 12, colors[3]);
    }
};

#endif