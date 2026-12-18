#ifndef ConstantPROMs_hpp
#define ConstantPROMs_hpp

#include <string>


class ConstantPROMs {
public:
  virtual ~ConstantPROMs() {
  }

  virtual std::string prom(int index) const = 0;

  virtual unsigned int bits(unsigned int dataLines) const = 0;

};


#endif
