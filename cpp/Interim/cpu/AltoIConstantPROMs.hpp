#ifndef AltoIConstantPROMs_hpp
#define AltoIConstantPROMs_hpp

#include "cpu/ConstantPROMs.hpp"

#include <string>


class AltoIConstantPROMs : public ConstantPROMs {
public:
  std::string prom(int index) const;

  unsigned int bits(unsigned int dataLines) const;

};


#endif
