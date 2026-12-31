#ifndef Listener_hpp
#define Listener_hpp

#include "audio/SoundSource.hpp"

#include <cmath>
#include <cstddef>
#include <vector>


class Listener {
private:
  static constexpr double TURN  = 6.283185307179586;
  static constexpr int    BLOCK = 4800;

  std::vector<double> _levels;

  double powerAt(double hertz, size_t first) const {
    double across = 0;
    double down   = 0;
    for (size_t frame = 0; frame < BLOCK; frame++) {
      const double turns  = hertz * (double) frame / FRAMES_PER_SECOND;
      const double window = 1 - std::cos(TURN * (double) frame / BLOCK);
      across += _levels[first + frame] * window * std::cos(TURN * turns);
      down += _levels[first + frame] * window * std::sin(TURN * turns);
    }
    return (across * across + down * down) / BLOCK / BLOCK;
  }

public:
  static constexpr int FRAMES_PER_SECOND = 48000;

  void hear(SoundSource* sound, double seconds) {
    for (int frame = 0; frame < (int) std::lround(seconds * FRAMES_PER_SECOND); frame++) {
      _levels.push_back((double) sound->nextLevel());
    }
  }

  static double decibels(double level) {
    return 20 * std::log10(level + 1e-9);
  }

  double loudness(double fromSecond, double toSecond) const {
    const size_t first = (size_t) std::lround(fromSecond * FRAMES_PER_SECOND);
    const size_t last  = (size_t) std::lround(toSecond * FRAMES_PER_SECOND);
    double       power = 0;
    for (size_t frame = first; frame < last; frame++) {
      power += _levels[frame] * _levels[frame];
    }
    return decibels(std::sqrt(power / (double) (last - first)));
  }

  double loudness() const {
    return loudness(0, (double) _levels.size() / FRAMES_PER_SECOND);
  }

  double loudnessBetween(double lowHertz, double highHertz) const {
    double power  = 0;
    int    blocks = 0;
    for (size_t first = 0; first + BLOCK <= _levels.size(); first += BLOCK) {
      for (double hertz = lowHertz; hertz < highHertz; hertz += 10) {
        power += 2 * powerAt(hertz, first) / 1.5;
      }
      blocks++;
    }
    return decibels(std::sqrt(power / blocks));
  }

  double loudestHertz(double lowHertz, double highHertz, double atSecond) const {
    const size_t first    = (size_t) std::lround(atSecond * FRAMES_PER_SECOND);
    double       loudest  = lowHertz;
    double       greatest = 0;
    for (double hertz = lowHertz; hertz < highHertz; hertz += 5) {
      const double power = powerAt(hertz, first);
      if (power > greatest) {
        greatest = power;
        loudest  = hertz;
      }
    }
    return loudest;
  }

};


#endif
