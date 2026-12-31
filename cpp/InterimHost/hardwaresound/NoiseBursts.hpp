#ifndef NoiseBursts_hpp
#define NoiseBursts_hpp

#include "hardwaresound/NoiseBurst.hpp"
#include "hardwaresound/ShapedNoise.hpp"

#include <vector>


class NoiseBursts {
private:
  ShapedNoise              _noise;
  std::vector<NoiseBurst*> _bursts;

  void forgetThoseOver(long long frame);

public:
  NoiseBursts(const std::vector<double>& decibels, int seed, int framesPerSecond);

  NoiseBursts(const NoiseBursts&) = delete;

  NoiseBursts& operator=(const NoiseBursts&) = delete;

  ~NoiseBursts();

  void forgetAll();

  void add(NoiseBurst* burst);

  double next(long long frame);

};


#endif
