#ifndef HardwareNoiseSink_hpp
#define HardwareNoiseSink_hpp

#include "hardwaresound/HardwareNoise.hpp"


class HardwareNoiseSink {
public:
  virtual ~HardwareNoiseSink() {
  }

  virtual void writeNoise(long long cycle, HardwareNoise noise, int size) = 0;

};


#endif
