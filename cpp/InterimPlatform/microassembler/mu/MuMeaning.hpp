#ifndef MuMeaning_hpp
#define MuMeaning_hpp

#include "microassembler/mu/MuSymbolType.hpp"


class MuMeaning {
private:
  static const int VALUE_BITS = 10;
  static const int VALUE_MASK = 01777;

  const MuSymbolType _type;
  const int          _value;

public:
  MuMeaning(MuSymbolType type, int value);

  explicit MuMeaning(int word);

  MuSymbolType type() const;

  int value() const;

  bool isClause() const;

  bool isDestination() const;

  bool isSource() const;

};


#endif
