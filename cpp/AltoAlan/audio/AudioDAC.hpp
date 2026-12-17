#ifndef AudioDAC_hpp
#define AudioDAC_hpp

#include "audio/AudioSink.hpp"
#include "audio/NoAudioSink.hpp"
#include "memory/IOArea.hpp"


class AudioDAC : public IOArea {
private:
  static const int ADDRESS = 0177776;

  IOArea* const _devices;
  NoAudioSink   _noAudioSink;
  AudioSink*    _audioSink;

  static bool isDAC(int address);

public:
  explicit AudioDAC(IOArea* devices);

  void connect(AudioSink* audioSink);

  unsigned short read(int address) const;

  void write(int address, unsigned short word);

};


#endif
