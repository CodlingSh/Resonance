#ifndef SCORE_H
#define SCORE_H

class Score {
  private:
    uint8_t x = 1;
    uint8_t y = 1;
    uint32_t currentScore = 0;
    uint8_t onesScore = 0;
    uint8_t tensScore = 0;
    uint8_t hundredsScore = 0;
    uint8_t thousandsScore = 0;
    uint8_t tenThousandsScore = 0;
    uint8_t hundredThousandsScore = 0;
    uint8_t millionsScore = 0;
    uint8_t tenMillionsScore = 0;
    boolean tensVis = false;
    boolean hundredsVis = false;
    boolean thousandsVis = false;
    boolean tenThousandsVis = false;
    boolean hundredThousandsVis = false;
    boolean millionsVis = false;
    boolean tenMillionsVis = false;
    uint8_t combo = 1;
  public:

  void incScore(uint8_t additionalScore) {
    currentScore += additionalScore;
    determineVisibility();
    setDigits();
  }

  void setCombo(uint8_t newCombo) {
    combo = newCombo;
  }

  uint8_t getCombo() {
    return combo;
  }

  const uint8_t* getDigitSpr(uint8_t digit) {
    switch(digit) {
        case 0:
            return ZERO;
            break;
        case 1:
            return ONE;
            break;
        case 2:
            return TWO;
            break;
        case 3:
            return THREE;
            break;
        case 4:
            return FOUR;
            break;
        case 5:
            return FIVE;
            break;
        case 6:
            return SIX;
            break;
        case 7:
            return SEVEN;
            break;
        case 8:
            return EIGHT;
            break;
        case 9:
            return NINE;
            break;
        default:
            return ZERO;
            break;
    }
  }

  void determineVisibility() {
    tensVis = currentScore >= 10;
    hundredsVis = currentScore >= 100;
    thousandsVis = currentScore >= 1000;
    tenThousandsVis = currentScore >= 10000;
    hundredThousandsVis = currentScore >= 100000;
    millionsVis = currentScore >= 1000000;
    tenMillionsVis = currentScore >= 10000000;
  }

  void setDigits() {
    onesScore = currentScore % 10;
    tensScore = (currentScore / 10) % 10;
    hundredsScore = (currentScore / 100) % 10;
    thousandsScore = (currentScore / 1000) % 10;
    tenThousandsScore = (currentScore / 10000) % 10;
    hundredThousandsScore = (currentScore / 100000) % 10;
    millionsScore = (currentScore / 1000000) % 10;
    tenMillionsScore = (currentScore / 10000000) % 10;
  }

  void draw() {
    // Draw score
    if (tenMillionsVis) {Gfx.drawSprite4(getDigitSpr(tenMillionsScore), x, y, 0);}
    if (millionsVis) {Gfx.drawSprite4(getDigitSpr(millionsScore), x+7, y, 0);}
    if (hundredThousandsVis) {Gfx.drawSprite4(getDigitSpr(hundredThousandsScore), x+14, y, 0);}
    if (tenThousandsVis) {Gfx.drawSprite4(getDigitSpr(tenThousandsScore), x+21, y, 0);}
    if (thousandsVis) {Gfx.drawSprite4(getDigitSpr(thousandsScore), x+28, y, 0);}
    if (hundredsVis) {Gfx.drawSprite4(getDigitSpr(hundredsScore), x+35, y, 0);}
    if (tensVis) {Gfx.drawSprite4(getDigitSpr(tensScore), x+42, y, 0);}
    Gfx.drawSprite4(getDigitSpr(onesScore), x+49, y, 0);

    // Draw multiplier
    Gfx.drawSprite4(MULTIPLIER, 118, 99, 0);
    Gfx.drawSprite4(getDigitSpr(combo), 118, 112, 0);
  }

  void gameOverDraw() {
    x = 36;
    y = 83;
    // Draw score
    if (tenMillionsVis) {Gfx.drawSprite4(getDigitSpr(tenMillionsScore), x, y, 0);}
    if (millionsVis) {Gfx.drawSprite4(getDigitSpr(millionsScore), x+7, y, 0);}
    if (hundredThousandsVis) {Gfx.drawSprite4(getDigitSpr(hundredThousandsScore), x+14, y, 0);}
    if (tenThousandsVis) {Gfx.drawSprite4(getDigitSpr(tenThousandsScore), x+21, y, 0);}
    if (thousandsVis) {Gfx.drawSprite4(getDigitSpr(thousandsScore), x+28, y, 0);}
    if (hundredsVis) {Gfx.drawSprite4(getDigitSpr(hundredsScore), x+35, y, 0);}
    if (tensVis) {Gfx.drawSprite4(getDigitSpr(tensScore), x+42, y, 0);}
    Gfx.drawSprite4(getDigitSpr(onesScore), x+49, y, 0);
  }
};

#endif