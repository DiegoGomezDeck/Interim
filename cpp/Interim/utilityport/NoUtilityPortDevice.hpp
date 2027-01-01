#ifndef NoUtilityPortDevice_hpp
#define NoUtilityPortDevice_hpp

#include "utilityport/UtilityPortDevice.hpp"


class NoUtilityPortDevice : public UtilityPortDevice {
public:
  void outputLatched(long long cycle, unsigned short word);

  unsigned short inputLines(long long cycle) const;

};


#endif
