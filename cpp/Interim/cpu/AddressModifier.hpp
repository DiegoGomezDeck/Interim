#ifndef AddressModifier_hpp
#define AddressModifier_hpp

#include "cpu/SpecialFunction2.hpp"
#include "words/Word16Field.hpp"


class AddressModifier {
private:
  static const Word16Field BUS_6_TO_15;

public:
  static const int NONE   = 0;
  static const int NEXT_6 = 010;
  static const int NEXT_7 = 4;

  int modify(SpecialFunction2 f2, unsigned short bus, unsigned short shifterOutput, bool aluc0) const;

};


#endif
