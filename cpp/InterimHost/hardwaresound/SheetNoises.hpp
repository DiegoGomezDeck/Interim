#ifndef SheetNoises_hpp
#define SheetNoises_hpp

#include "dover/SheetObserver.hpp"
#include "hardwaresound/HardwareNoiseSink.hpp"


class SheetNoises : public SheetObserver {
private:
  HardwareNoiseSink* _noises;

public:
  explicit SheetNoises(HardwareNoiseSink* noises);

  void connect(HardwareNoiseSink* noises);

  void sheetFed(long long cycle) override;

};


#endif
