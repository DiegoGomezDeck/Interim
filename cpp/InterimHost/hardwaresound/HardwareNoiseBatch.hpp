#ifndef HardwareNoiseBatch_hpp
#define HardwareNoiseBatch_hpp

#include "hardwaresound/HardwareNoiseSink.hpp"

#include <vector>


class HardwareNoiseBatch : public HardwareNoiseSink {
private:
  std::vector<long long>     _cycles;
  std::vector<HardwareNoise> _noises;
  std::vector<int>           _sizes;

public:
  HardwareNoiseBatch();

  void writeNoise(long long cycle, HardwareNoise noise, int size) override;

  bool isEmpty() const;

  const std::vector<long long>& cycles() const;

  const std::vector<HardwareNoise>& noises() const;

  const std::vector<int>& sizes() const;

  void clear();

};


#endif
