#ifndef DriveUnderTheDesk_hpp
#define DriveUnderTheDesk_hpp

#include "panels/PageRect.hpp"
#include "room/AltoDevice.hpp"
#include "room/AltoFrames.hpp"
#include "room/DeviceLetters.hpp"
#include "room/DrawnDevice.hpp"


class DriveUnderTheDesk {
private:
  static constexpr double DESK_WIDTH        = 490;
  static constexpr double LEFT_OF_THE_MOUSE = 190;
  static constexpr double LAMP              = 18;
  static constexpr double LEAST_LAMP        = 6.4;
  static constexpr double GAP               = 3;
  static constexpr double WIDEST_NAME       = 150;
  static constexpr double LARGEST_NAME      = 12;

  PageRect      _desk;
  double        _unit;
  AltoDevice    _drive;
  DeviceLetters _letters;

  double nameWidth() const;

  double lampSide() const;

  double left() const;

  PageRect onTheFront(double left, double width, double height) const;

public:
  DriveUnderTheDesk(const AltoFrames& alto, const AltoDevice& drive);

  PageRect lamp() const;

  DrawnDevice drawn() const;

};


#endif
