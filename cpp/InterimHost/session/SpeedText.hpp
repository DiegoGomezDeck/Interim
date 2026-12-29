#ifndef SpeedText_hpp
#define SpeedText_hpp

#include "session/Speed.hpp"

#include <string>


class SpeedText {
private:
  static std::string withOneDecimal(double value);

  static std::string withTwoDecimals(double value);

public:
  static std::string of(const Speed& speed);

  static std::string ratio(const Speed& speed);

  static std::string withFrameTime(const Speed& speed);

};


#endif
