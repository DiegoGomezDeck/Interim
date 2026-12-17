#ifndef AudioSinkSpy_hpp
#define AudioSinkSpy_hpp

#include "audio/AudioSink.hpp"

#include <vector>


class AudioSinkSpy : public AudioSink {
private:
  std::vector<unsigned short> _samples;

public:
  AudioSinkSpy() :
  _samples()
  {
  }

  const std::vector<unsigned short>& samples() const {
    return _samples;
  }

  void writeSample(unsigned short sample) override {
    _samples.push_back(sample);
  }
};


#endif
