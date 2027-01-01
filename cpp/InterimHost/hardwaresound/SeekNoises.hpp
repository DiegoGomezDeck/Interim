#ifndef SeekNoises_hpp
#define SeekNoises_hpp

#include "disk/SeekObserver.hpp"
#include "hardwaresound/HardwareNoiseSink.hpp"


class SeekNoises : public SeekObserver {
private:
  HardwareNoiseSink* _noises;

  static HardwareNoise noiseOf(const DiabloModel& model);

public:
  explicit SeekNoises(HardwareNoiseSink* noises);

  void connect(HardwareNoiseSink* noises);

  void seekStarted(long long cycle, DiskUnit unit, const DiabloModel& model, int from, int to) override;

};


#endif
