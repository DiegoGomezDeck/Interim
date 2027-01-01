#ifndef PrintedSheets_hpp
#define PrintedSheets_hpp

#include "panels/PageRect.hpp"

#include <vector>


class PrintedSheets {
private:
  static constexpr double DOVER_WIDTH  = 1987;
  static constexpr double MIDDLE       = 124;
  static constexpr double BOX_TOP      = 144;
  static constexpr double BOX_WIDTH    = 220;
  static constexpr double BOX_HEIGHT   = 382;
  static constexpr double SHEET_TOP    = 262;
  static constexpr double SHEET_WIDTH  = 200;
  static constexpr double SHEET_HEIGHT = 262;
  static constexpr double STEP         = 16;
  static constexpr double MARK_FOOT    = 126;
  static constexpr double MARK_WIDTH   = 65;
  static constexpr double LEAST_MARK   = 17.1;
  static constexpr double HYTYPE_WIDTH = 597;
  static constexpr double HYTYPE_MARK  = 84;
  static constexpr double MARK_MIDDLE  = 62;
  static constexpr double HYTYPE_FOOT  = 94;
  static constexpr double ICON_MARK    = 21;
  static constexpr double MARK_SHAPE   = 1.3;
  static constexpr double BEFORE_ICON  = 12;
  static constexpr double OVER_ICON    = 8;

  int      _machine;
  PageRect _mark;
  bool     _hasBox;
  PageRect _box;
  PageRect _lastSheet;
  double   _step;

  static PageRect markStandingOn(const PagePoint& foot, double width);

  PrintedSheets(int machine, const PageRect& mark, bool hasBox, const PageRect& box, const PageRect& lastSheet, double step);

public:
  static constexpr int    MOST_PILED = 8;
  static constexpr double FOLD       = 0.29;
  static constexpr double DIGITS     = 0.63;

  static PrintedSheets ofADover(int machine, const PageRect& dover);

  static PrintedSheets ofAHyType(int machine, const PageRect& hyType);

  static PrintedSheets ofAnIcon(int machine, const PageRect& icon);

  int machine() const;

  const PageRect& mark() const;

  bool hasBox() const;

  const PageRect& box() const;

  std::vector<PageRect> piled(int sheets) const;

  PageRect button() const;

  bool operator==(const PrintedSheets& other) const;

};


#endif
