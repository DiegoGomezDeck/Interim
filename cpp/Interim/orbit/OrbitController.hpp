#ifndef OrbitController_hpp
#define OrbitController_hpp

#include "orbit/ROSInterface.hpp"


class OrbitController {
private:
  static const int STABLE_ROS       = 040;
  static const int RESET            = 1;
  static const int WHICH            = 4;
  static const int SLOTTAKE         = 0100;
  static const int ESS              = 0200;
  static const int AUX_SHIFT        = 8;
  static const int STATUS_ADDRESSES = 077;

  ROSInterface* const _ros;
  bool                _iacs;
  bool                _slotTake;
  int                 _statusAddress;

  void resetOrbit();

public:
  explicit OrbitController(ROSInterface* ros);

  void control(unsigned short word);

  unsigned short status() const;

  bool iacs() const;

  bool slotTake() const;

};


#endif
