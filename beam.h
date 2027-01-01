#ifndef BEAM_H
#define BEAM_H

extern uint8_t difficulty;

class Beam {
  private:
    bool active = false;
    uint8_t x = 1;
    uint8_t colors[5] = {15, 13, 11, 9, 7};
    uint8_t colorIndex = 0;
    uint8_t restartDelay = 136;
    uint8_t sweepCount = 0;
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
          colorIndex = (colorIndex + 1) % 5;
          if (difficulty < 9) {
            sweepCount++;
                  
            if (sweepCount >= 6) {
              sweepCount = 0;
              difficulty++;
            }
          }
        }
      }
      else if (!active) {
        restartDelay--;

        if (restartDelay <= 0) {
          restartDelay = 136;
          active = true;
          x = 2;
        }
      }

      if ((x - 2) % 28 == 0 && active) {
        audio::sfx(SFX_BEAM);
      }
    }

    void shuffleColors() {
      uint8_t tempColor = 0;
      uint8_t j = 0;

      for (uint8_t i = 0; i < 5; i++) {
        j = random(i, 5);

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
      Gfx.fillRect(115, 72, 12, 12, colors[4]);

      // Color the border based off the beam
      // Draw borders
      Gfx.drawFastVLine(0, 14, 114, colors[colorIndex] - 1);
      Gfx.drawFastVLine(113, 14, 114, colors[colorIndex] - 1);
      Gfx.drawFastHLine(1, 14, 127, colors[colorIndex] - 1);
      Gfx.drawFastHLine(1, 127, 112, colors[colorIndex] - 1);
    }
};

#endif