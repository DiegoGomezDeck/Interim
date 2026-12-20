#ifndef OrbitController_hpp
#define OrbitController_hpp

#include "cpu/PriorityEncoder.hpp"
#include "orbit/ROSInterface.hpp"


class OrbitController {
private:
  static const int STABLE_ROS       = 040;
  static const int RESET            = 1;
  static const int WHICH            = 4;
  static const int SET_GOAWAY       = 010;
  static const int SLOTTAKE         = 0100;
  static const int ESS              = 0200;
  static const int AUX_SHIFT        = 8;
  static const int STATUS_ADDRESSES = 077;
  static const int PRINTERS         = 4;

  PriorityEncoder* const _wakeups;
  ROSInterface* const    _ros;
  bool                   _run;
  bool                   _iacs;
  bool                   _goAway;
  bool                   _slotTake;
  int                    _statusAddress;

  void resetOrbit();

  void updateWakeup();

public:
  OrbitController(PriorityEncoder* wakeups, ROSInterface* ros);

  void startf(unsigned short bus);

  void block();

  void boot();

  void control(unsigned short word);

  unsigned short status() const;

  void dbcWidthSet(unsigned short word);

  bool iacs() const;

  bool slotTake() const;

};


#endif
