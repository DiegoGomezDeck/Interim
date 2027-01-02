#ifndef MuSymbol_hpp
#define MuSymbol_hpp

#include "microassembler/mu/MuMeaning.hpp"


class MuSymbol {
private:
  static const int ALU_OF_THE_BUS = 000002;

  const MuMeaning _meaning;
  const MuMeaning _asSource;
  const int       _attributes;

public:
  static constexpr int L   = 4;
  static constexpr int BUS = 2;
  static constexpr int ALU = 1;

  MuSymbol(const MuMeaning& meaning, const MuMeaning& asSource, int attributes);

  static MuSymbol registerNumbered(int number);

  static MuSymbol constantAt(int address, bool isMask);

  const MuMeaning& meaning() const;

  const MuMeaning& asSource() const;

  int needs() const;

  int defines() const;

  bool definesALUOfTheBus() const;

};


#endif
