#include "PiRun.hpp"

#include "words/Word16.hpp"

#include <vector>


static const int REPORT            = 0176000;
static const int SUMMED            = REPORT + 1;
static const int PAIRS             = 0160000;
static const int FONT              = 0174600;
static const int FONT_WORDS        = 4;
static const int DIGITS            = 10;
static const int DECIMALS_IN_A_ROW = 70;
static const int ROW_LINES         = 26;
static const int FIRST_LINE        = 10;
static const int FIRST_BYTE        = 4;
static const int CHARACTER_LINES   = 16;
static const int LINES_IN_A_WORD   = 4;
static const int LOW_BYTE          = 0377;
static const int PICTURE_WORDS     = 36;
static const int LIMB              = 10000;
static const int LIMB_DIGITS       = 4;
static const int TERMS             = 7000;

PiRun::PiRun(const PROMImages* proms) :
  MicrocodeRun(proms, REPORT)
{
}

bool PiRun::isSummed() const {
  return wordAt(SUMMED) == Word16::ALL_ONES;
}

bool PiRun::isPictureInItsPlace() const {
  bool hasDots = false;
  for (int line = 0; line < FrameBuffer::HEIGHT; line++) {
    for (int word = 0; word < PICTURE_WORDS; word++) {
      hasDots = hasDots || frameBuffer().word(line, word) != 0;
    }
    for (int word = PICTURE_WORDS; word < FrameBuffer::SCANLINE_WORDS; word++) {
      if (frameBuffer().word(line, word) != 0) {
        return false;
      }
    }
  }
  return hasDots;
}

std::string PiRun::decimals() const {
  std::string text;
  for (int decimal = 0; decimal < DECIMALS; decimal++) {
    const int pair = wordAt(PAIRS + decimal / 2);
    text += std::to_string(decimal % 2 == 0 ? pair / DIGITS : pair % DIGITS);
  }
  return text;
}

char PiRun::characterAt(int decimal) const {
  const int line = FIRST_LINE + decimal / DECIMALS_IN_A_ROW * ROW_LINES;
  const int byte = FIRST_BYTE + decimal % DECIMALS_IN_A_ROW;
  for (int digit = 0; digit < DIGITS; digit++) {
    int same = 0;
    for (int row = 0; row < CHARACTER_LINES; row++) {
      const int drawn = frameBuffer().word(line + row, byte / 2) >> (byte % 2 == 0 ? Word16::BITS / 2 : 0) & LOW_BYTE;
      const int font  = wordAt(FONT + digit * FONT_WORDS + row / LINES_IN_A_WORD) >> (row % LINES_IN_A_WORD < 2 ? Word16::BITS / 2 : 0) & LOW_BYTE;
      same += drawn == font ? 1 : 0;
    }
    if (same == CHARACTER_LINES) {
      return (char) ('0' + digit);
    }
  }
  return '?';
}

std::string PiRun::screen() const {
  std::string text;
  for (int decimal = 0; decimal < DECIMALS; decimal++) {
    text.push_back(characterAt(decimal));
  }
  return text;
}

static void multiply(std::vector<int>* limbs, int factor) {
  int carry = 0;
  for (size_t limb = limbs->size(); limb > 0; limb--) {
    const int product  = (*limbs)[limb - 1] * factor + carry;
    (*limbs)[limb - 1] = product % LIMB;
    carry              = product / LIMB;
  }
  (*limbs)[0] += carry * LIMB;
}

static void divide(std::vector<int>* limbs, int divisor) {
  int rest = 0;
  for (int& limb : *limbs) {
    const int dividend = rest * LIMB + limb;
    limb               = dividend / divisor;
    rest               = dividend % divisor;
  }
}

std::string PiRun::referenceDecimals() {
  const int        integer = 2;
  const size_t     spare   = 4;
  std::vector<int> limbs((size_t) (DECIMALS / LIMB_DIGITS) + spare, 0);
  for (int term = TERMS; term > 0; term--) {
    limbs[0] += integer;
    multiply(&limbs, term);
    divide(&limbs, 2 * term + 1);
  }
  std::string text;
  for (size_t limb = 1; limb < limbs.size(); limb++) {
    text += std::to_string(LIMB + limbs[limb]).substr(1);
  }
  return text.substr(0, (size_t) DECIMALS);
}
