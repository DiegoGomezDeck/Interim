#ifndef SoundSourceFake_hpp
#define SoundSourceFake_hpp

#include "SharedConversions.hpp"
#include "audio/SoundSource.hpp"

#include <vector>


class SoundSourceFake : public SoundSource {
private:
  const std::vector<float> _levels;
  int                      _next;

public:
  explicit SoundSourceFake(const std::vector<float>& levels) :
    _levels(levels),
    _next(0)
  {
  }

  float nextLevel() override {
    return _levels[SharedConversions::toIndex(_next++)];
  }

};


#endif
