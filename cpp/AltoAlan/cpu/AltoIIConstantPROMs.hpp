#ifndef AltoIIConstantPROMs_hpp
#define AltoIIConstantPROMs_hpp

#include "cpu/ConstantPROMs.hpp"

#include <string>


class AltoIIConstantPROMs : public ConstantPROMs {
private:
  static const unsigned int NIBBLE = 0xFu;

public:
  std::string prom(int index) const;

  unsigned int bits(unsigned int dataLines) const;

};


#endif
