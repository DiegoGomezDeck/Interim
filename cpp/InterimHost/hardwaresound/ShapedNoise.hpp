#ifndef ShapedNoise_hpp
#define ShapedNoise_hpp

#include "hardwaresound/BandLevels.hpp"
#include "hardwaresound/BandPass.hpp"
#include "hardwaresound/WhiteNoise.hpp"

#include <vector>


class ShapedNoise {
private:
  const BandLevels       _bandLevels;
  WhiteNoise             _white;
  std::vector<BandPass*> _bands;
  std::vector<BandPass*> _edges;
  std::vector<double>    _gains;

  static double gainFor(double low, double high, int framesPerSecond);

public:
  ShapedNoise(const std::vector<double>& decibels, int seed, int framesPerSecond);

  ShapedNoise(const ShapedNoise&) = delete;

  ShapedNoise& operator=(const ShapedNoise&) = delete;

  ~ShapedNoise();

  double next();

};


#endif
