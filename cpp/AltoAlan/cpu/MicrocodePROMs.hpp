#ifndef MicrocodePROMs_hpp
#define MicrocodePROMs_hpp

#include <string>


class MicrocodePROMs {
public:
  virtual ~MicrocodePROMs() {
  }

  virtual int proms() const = 0;

  virtual std::string prom(int index) const = 0;

  virtual int nibbles() const = 0;

  virtual int firstAddress(int index) const = 0;

  virtual int firstBit(int index) const = 0;

};


#endif
