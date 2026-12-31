#ifndef RoomSpeakers_hpp
#define RoomSpeakers_hpp

#include "audio/AudioSink.hpp"
#include "audio/FocusLoudness.hpp"
#include "audio/ResamplingAudioSink.hpp"
#include "audio/SoundSource.hpp"

#include <vector>


class RoomSpeakers : public SoundSource {
private:
  std::vector<ResamplingAudioSink*> _speakers;
  FocusLoudness                     _loudness;

public:
  RoomSpeakers(int altos, int framesPerSecond);

  RoomSpeakers(const RoomSpeakers&) = delete;

  RoomSpeakers& operator=(const RoomSpeakers&) = delete;

  ~RoomSpeakers();

  AudioSink* speakerOf(int alto) const;

  void focus(int alto);

  float nextLevel() override;

};


#endif
