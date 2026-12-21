#ifndef MachineDisplays_hpp
#define MachineDisplays_hpp

#include "MachineDisplay.hpp"
#include "screen/AltoScreen.hpp"

#include <memory>


class MachineDisplays {
public:
  virtual ~MachineDisplays() {
  }

  virtual std::unique_ptr<MachineDisplay> displayOf(int machine, const AltoScreen* screen) const = 0;

};


#endif
