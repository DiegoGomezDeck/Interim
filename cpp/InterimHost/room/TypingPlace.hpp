#ifndef TypingPlace_hpp
#define TypingPlace_hpp

#include "panels/PageRect.hpp"


class TypingPlace {
private:
  static constexpr double HYTYPE_WIDTH   = 597;
  static constexpr double SHEET_LEFT     = 150;
  static constexpr double SHEET_WIDTH    = 300;
  static constexpr double SHEET_SHAPE    = 11 / 8.5;
  static constexpr double BLANK_AT_TOP   = 51;
  static constexpr double UNDER_THE_LINE = 10;
  static constexpr double ROLLER         = 96;
  static constexpr double HIGHEST        = 260;
  static constexpr double EDGE           = 10;
  static constexpr double SLOT_LEFT      = 60;
  static constexpr double SLOT_TOP       = 128;
  static constexpr double SLOT_WIDTH     = 477;
  static constexpr double SLOT_HEIGHT    = 46;
  static constexpr double CARRIAGE_TOP   = 136;
  static constexpr double CARRIAGE_WIDTH = 40;
  static constexpr double CARRIAGE_HIGH  = 30;

  int      _machine;
  PageRect _hyType;
  double   _ceiling;
  double   _unit;

  PageRect inUnits(double x, double y, double width, double height) const;

public:
  TypingPlace(int machine, const PageRect& hyType, double ceiling);

  int machine() const;

  PageRect opening() const;

  PageRect sheet() const;

  PageRect inked() const;

  PageRect slot() const;

  PageRect carriage() const;

  double travel() const;

  bool operator==(const TypingPlace& other) const;

};


#endif
