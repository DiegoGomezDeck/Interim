#ifndef OrbitController_hpp
#define OrbitController_hpp

#include "orbit/ROSInterface.hpp"


class OrbitController {
private:
  static const int STABLE_ROS     = 040;
  static const int STATUS_ADDRESS = 0;

  ROSInterface* const _ros;
  bool                      _iacs;

public:
  explicit OrbitController(ROSInterface* ros);

  void control(unsigned short word);

  unsigned short status() const;

  bool iacs() const;

};


#endif
