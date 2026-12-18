#ifndef ResamplingAudioSink_hpp
#define ResamplingAudioSink_hpp

#include "audio/AudioSink.hpp"


class ResamplingAudioSink : public AudioSink {
private:
  static constexpr float MID_SCALE = 32768.0f;

public:
  static float level(unsigned short sample);

  void writeSample(unsigned short sample) override;

};


#endif
