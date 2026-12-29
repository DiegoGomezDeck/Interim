#ifndef RoomButton_hpp
#define RoomButton_hpp

#include "panels/PagePoint.hpp"

#include <string>


class RoomButton {
public:
  static constexpr double NOTICE_SECONDS = 2;
  static constexpr double HOLD_SECONDS   = 2;
  static constexpr double STILL          = 10;

  static std::string name();

  static std::string detail();

  static std::string howToBringBack();

  static bool isStill(const PagePoint& start, const PagePoint& now);

};


#endif
