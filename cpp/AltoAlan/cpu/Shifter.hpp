#ifndef Shifter_hpp
#define Shifter_hpp

#include "cpu/SpecialFunction1.hpp"


class Shifter {
private:
  static const int TO_BIT_0 = 15;
  static const int BIT_15   = 1;

public:
  unsigned short shift(SpecialFunction1 f1, unsigned short l) const;

  unsigned short rotate(SpecialFunction1 f1, unsigned short l, bool carry) const;

  bool rotatedCarry(SpecialFunction1 f1, unsigned short l, bool carry) const;

  unsigned short magic(SpecialFunction1 f1, unsigned short l, unsigned short t) const;

};


#endif
