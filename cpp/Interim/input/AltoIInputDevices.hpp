#ifndef AltoIInputDevices_hpp
#define AltoIInputDevices_hpp

#include "input/InputDevices.hpp"


class AltoIInputDevices : public InputDevices {
public:
  AltoIInputDevices();

  unsigned short read(int address) const;

};


#endif
