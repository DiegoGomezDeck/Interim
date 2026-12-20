#include "DoverEngine.hpp"

#include "words/Word16.hpp"


unsigned short DoverEngine::statusWord(int word) const {
  if (word == SPECIAL_0_TO_15) {
    return Word16::fromInt(LS4 | LASER_ON | READY_TEMP);
  }
  if (word == SPECIAL_16_TO_31) {
    return Word16::fromInt(AC_MONITOR | LS24_AND_LS31);
  }
  return 0;
}
