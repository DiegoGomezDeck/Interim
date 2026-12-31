#ifndef SeekNoises_hpp
#define SeekNoises_hpp

#include "disk/SeekObserver.hpp"
#include "hardwaresound/HardwareNoiseSink.hpp"


class SeekNoises : public SeekObserver {
private:
  HardwareNoiseSink* _noises;

public:
  explicit SeekNoises(HardwareNoiseSink* noises);

  void connect(HardwareNoiseSink* noises);

  void seekStarted(long long cycle, DiskUnit unit, int from, int to) override;

};


#endif
