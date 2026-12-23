#ifndef SpeedText_hpp
#define SpeedText_hpp

#include "session/Speed.hpp"

#include <string>


class SpeedText {
public:
  static std::string of(const Speed& speed);

  static std::string ratio(const Speed& speed);

  static std::string withFrameTime(const Speed& speed);

};


#endif
