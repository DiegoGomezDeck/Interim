#ifndef NoHardwareNoiseSink_hpp
#define NoHardwareNoiseSink_hpp

#include "hardwaresound/HardwareNoiseSink.hpp"


class NoHardwareNoiseSink : public HardwareNoiseSink {
public:
  void writeNoise(long long cycle, HardwareNoise noise, int size) override;

};


#endif
