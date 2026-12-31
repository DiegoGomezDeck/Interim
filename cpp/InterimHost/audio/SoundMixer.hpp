#ifndef SoundMixer_hpp
#define SoundMixer_hpp

#include "audio/SoundSource.hpp"

#include <vector>


class SoundMixer : public SoundSource {
private:
  static constexpr float LOUDEST = 1.0f;

  const std::vector<SoundSource*> _sources;

public:
  static float playable(float level);

  explicit SoundMixer(const std::vector<SoundSource*>& sources);

  float nextLevel() override;

};


#endif
