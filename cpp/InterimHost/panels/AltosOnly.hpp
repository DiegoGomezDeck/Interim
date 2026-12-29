#ifndef AltosOnly_hpp
#define AltosOnly_hpp

#include "panels/PagePoint.hpp"

#include <string>


class AltosOnly {
public:
  static constexpr double NOTICE_SECONDS = 2;
  static constexpr double HOLD_SECONDS   = 2;
  static constexpr double STILL          = 10;

  static std::string name();

  static std::string detail();

  static std::string howToLeave();

  static bool isStill(const PagePoint& start, const PagePoint& now);

};


#endif
