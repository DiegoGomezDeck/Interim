#ifndef DispatchPROMChip_hpp
#define DispatchPROMChip_hpp

#include <string>


class DispatchPROMChip {
public:
  virtual ~DispatchPROMChip() {
  }

  virtual std::string prom() const = 0;

  virtual unsigned int dispatchOf(unsigned int dataLines) const = 0;

};


#endif
