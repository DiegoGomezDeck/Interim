#ifndef AudioDAC_hpp
#define AudioDAC_hpp

#include "audio/AudioSink.hpp"
#include "audio/NoAudioSink.hpp"
#include "memory/IOArea.hpp"
#include "timing/CycleClock.hpp"
#include "timing/NoCycleClock.hpp"


class AudioDAC : public IOArea {
private:
  static const int ADDRESS = 0177776;

  IOArea* const     _devices;
  NoAudioSink       _noAudioSink;
  NoCycleClock      _noCycleClock;
  AudioSink*        _audioSink;
  const CycleClock* _clock;

  static bool isDAC(int address);

public:
  explicit AudioDAC(IOArea* devices);

  void connect(AudioSink* audioSink, const CycleClock* clock);

  unsigned short read(int address) const;

  void write(int address, unsigned short word);

};


#endif
