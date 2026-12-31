#ifndef HardwareNoiseSinkSpy_hpp
#define HardwareNoiseSinkSpy_hpp

#include "hardwaresound/HardwareNoiseSink.hpp"

#include <vector>


class HardwareNoiseSinkSpy : public HardwareNoiseSink {
private:
  std::vector<long long>     _cycles;
  std::vector<HardwareNoise> _noises;
  std::vector<int>           _sizes;

public:
  HardwareNoiseSinkSpy() :
    _cycles(),
    _noises(),
    _sizes()
  {
  }

  void writeNoise(long long cycle, HardwareNoise noise, int size) override {
    _cycles.push_back(cycle);
    _noises.push_back(noise);
    _sizes.push_back(size);
  }

  std::vector<long long> cyclesOf(HardwareNoise noise) const {
    std::vector<long long> cycles;
    for (size_t index = 0; index < _noises.size(); index++) {
      if (_noises[index] == noise) {
        cycles.push_back(_cycles[index]);
      }
    }
    return cycles;
  }

  std::vector<int> sizesOf(HardwareNoise noise) const {
    std::vector<int> sizes;
    for (size_t index = 0; index < _noises.size(); index++) {
      if (_noises[index] == noise) {
        sizes.push_back(_sizes[index]);
      }
    }
    return sizes;
  }

};


#endif
