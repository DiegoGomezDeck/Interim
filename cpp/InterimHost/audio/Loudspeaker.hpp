#ifndef Loudspeaker_hpp
#define Loudspeaker_hpp

#include "audio/AudioSink.hpp"
#include "audio/NoAudioSink.hpp"
#include "utilityport/UtilityPortDevice.hpp"


class Loudspeaker : public UtilityPortDevice {
public:
  static constexpr unsigned short PUSHED = 0120000;

private:
  static constexpr unsigned short AT_REST   = 0100000;
  static constexpr int            UTILOUT_9 = 0000100;

  NoAudioSink _noAudioSink;
  AudioSink*  _audioSink;
  bool        _isPushed;

public:
  Loudspeaker();

  Loudspeaker(const Loudspeaker&) = delete;

  Loudspeaker& operator=(const Loudspeaker&) = delete;

  void connect(AudioSink* audioSink);

  void outputLatched(long long cycle, unsigned short word) override;

  unsigned short inputLines(long long cycle) const override;

};


#endif
