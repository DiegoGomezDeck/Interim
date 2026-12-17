#include "Shifter.hpp"

#include "words/Word16.hpp"


unsigned short Shifter::shift(SpecialFunction1 f1, unsigned short l) const {
  switch (f1) {
    case SpecialFunction1::L_LSH_1:
      return Word16::shiftLeft(l, 1);
    case SpecialFunction1::L_RSH_1:
      return Word16::shiftRight(l, 1);
    case SpecialFunction1::L_LCY_8:
      return Word16::cycleLeft(l, 8);
    default:
      return l;
  }
}

unsigned short Shifter::rotate(SpecialFunction1 f1, unsigned short l, bool carry) const {
  switch (f1) {
    case SpecialFunction1::L_LSH_1:
      return Word16::fromInt(shift(f1, l) | Word16::bitOf(carry));
    case SpecialFunction1::L_RSH_1:
      return Word16::fromInt(shift(f1, l) | Word16::bitOf(carry) << TO_BIT_0);
    default:
      return shift(f1, l);
  }
}

bool Shifter::rotatedCarry(SpecialFunction1 f1, unsigned short l, bool carry) const {
  switch (f1) {
    case SpecialFunction1::L_LSH_1:
      return Word16::isNegative(l);
    case SpecialFunction1::L_RSH_1:
      return (l & BIT_15) != 0;
    default:
      return carry;
  }
}

unsigned short Shifter::magic(SpecialFunction1 f1, unsigned short l, unsigned short t) const {
  switch (f1) {
    case SpecialFunction1::L_LSH_1:
      return rotate(f1, l, Word16::isNegative(t));
    case SpecialFunction1::L_RSH_1:
      return rotate(f1, l, (t & BIT_15) != 0);
    default:
      return shift(f1, l);
  }
}
