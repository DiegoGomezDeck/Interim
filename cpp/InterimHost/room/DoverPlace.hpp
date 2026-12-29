#ifndef DoverPlace_hpp
#define DoverPlace_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/AltoDevice.hpp"
#include "room/AltoFrames.hpp"
#include "room/AltoGroup.hpp"
#include "room/AltoPortrait.hpp"
#include "room/DrawnBox.hpp"
#include "room/DrawnDevice.hpp"

#include <vector>


class DoverPlace {
private:
  static constexpr double WIDTH              = 1739;
  static constexpr double HEIGHT             = 1054;
  static constexpr double MONITOR_WIDTH      = 310;
  static constexpr double SHOWN_ALONE        = 1.25;
  static constexpr double SHOWN_BY_FURNITURE = 1.5;
  static constexpr double GAP                = 8;
  static constexpr double FOOT               = 24;
  static constexpr double LARGE_NAME         = 12;
  static constexpr double SMALL_NAME         = 10;
  static constexpr double LARGE_FROM         = 0.45;
  static constexpr double NAME_WIDTH         = 48;
  static constexpr double WIRE               = 2;
  static constexpr double HALO               = 1;

  AltoFrames   _alto;
  AltoPortrait _portrait;
  bool         _hasFurniture;
  double       _unit;

  static double scaleIn(AltoPortrait portrait);

  static double shownBy(bool hasFurniture);

  double floorBehind() const;

  double floorBeside() const;

  bool isUnder() const;

  double partOfTheWay(double left, double width) const;

  PageRect frameBehind() const;

  PageRect frame() const;

  double firstShown() const;

  PageRect nameIn(const PageRect& frame) const;

  static void addWire(const PageRect& wire, std::vector<DrawnBox>* boxes);

  void addWireTo(const PageRect& frame, std::vector<DrawnBox>* boxes) const;

public:
  DoverPlace(const AltoFrames& alto, AltoPortrait portrait, bool hasFurniture);

  static AltoGroup behind(const PageSize& alto, AltoPortrait portrait, bool hasFurniture);

  static AltoGroup under(const PageSize& alto);

  DrawnDevice drawn(const AltoDevice& dover) const;

  std::vector<DrawnBox> boxes() const;

};


#endif
