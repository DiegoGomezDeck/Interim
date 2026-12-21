#ifndef AudioSampleBatch_hpp
#define AudioSampleBatch_hpp

#include "audio/AudioSink.hpp"

#include <vector>


class AudioSampleBatch : public AudioSink {
private:
  std::vector<long long>      _cycles;
  std::vector<unsigned short> _samples;

public:
  AudioSampleBatch();

  void writeSample(long long cycle, unsigned short sample) override;

  bool isEmpty() const;

  const std::vector<long long>& cycles() const;

  const std::vector<unsigned short>& samples() const;

  void clear();

};


#endif
