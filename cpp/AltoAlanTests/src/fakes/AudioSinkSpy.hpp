#ifndef AudioSinkSpy_hpp
#define AudioSinkSpy_hpp

#include "audio/AudioSink.hpp"

#include <vector>


class AudioSinkSpy : public AudioSink {
private:
  std::vector<long long>      _cycles;
  std::vector<unsigned short> _samples;

public:
  AudioSinkSpy() :
  _cycles(),
  _samples()
  {
  }

  const std::vector<long long>& cycles() const {
    return _cycles;
  }

  const std::vector<unsigned short>& samples() const {
    return _samples;
  }

  void writeSample(long long cycle, unsigned short sample) override {
    _cycles.push_back(cycle);
    _samples.push_back(sample);
  }
};


#endif
