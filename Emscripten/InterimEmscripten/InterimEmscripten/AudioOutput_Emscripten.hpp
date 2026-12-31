#ifndef AudioOutput_Emscripten_hpp
#define AudioOutput_Emscripten_hpp

#include "audio/AudioSink.hpp"
#include "audio/ResamplingAudioSink.hpp"
#include "audio/SoundMixer.hpp"
#include "hardwaresound/RoomHardwareSound.hpp"

#include <emscripten/val.h>

#include <vector>


class AudioOutput_Emscripten {
public:
  static constexpr int BLOCK_FRAMES = 2048;

private:
  emscripten::val     _context;
  ResamplingAudioSink _sink;
  RoomHardwareSound   _hardwareSound;
  SoundMixer          _mixer;
  std::vector<float>  _block;
  emscripten::val     _processor;
  emscripten::val     _resume;

  void listenForGestures(const char* method) const;

public:
  explicit AudioOutput_Emscripten(int altos);

  AudioOutput_Emscripten(const AudioOutput_Emscripten&) = delete;

  AudioOutput_Emscripten& operator=(const AudioOutput_Emscripten&) = delete;

  ~AudioOutput_Emscripten();

  AudioSink* sink();

  RoomHardwareSound* hardwareSound();

  const float* render(int frames);

};


#endif
