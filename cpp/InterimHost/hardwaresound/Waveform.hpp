#ifndef Waveform_hpp
#define Waveform_hpp

#include "hardwaresound/Tone.hpp"

#include <vector>


class Waveform {
private:
  static constexpr int POINTS = 1 << 15;

  std::vector<double> _points;

public:
  explicit Waveform(const std::vector<Tone>& tones);

  double at(double turn) const;

};


#endif
