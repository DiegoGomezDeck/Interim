#ifndef UtilityPort_hpp
#define UtilityPort_hpp

#include "memory/IOArea.hpp"
#include "timing/CycleClock.hpp"
#include "timing/NoCycleClock.hpp"
#include "utilityport/NoUtilityPortDevice.hpp"
#include "utilityport/UtilityPortDevice.hpp"


class UtilityPort : public IOArea {
private:
  static const int ADDRESS = 0177016;

  IOArea* const       _devices;
  NoUtilityPortDevice _noDevice;
  NoCycleClock        _noCycleClock;
  UtilityPortDevice*  _device;
  const CycleClock*   _clock;

  static bool isUTILOUT(int address);

public:
  explicit UtilityPort(IOArea* devices);

  void plug(UtilityPortDevice* device, const CycleClock* clock);

  unsigned short read(int address) const;

  void write(int address, unsigned short word);

};


#endif
