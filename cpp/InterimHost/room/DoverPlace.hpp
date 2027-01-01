#ifndef DoverPlace_hpp
#define DoverPlace_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/AltoDevice.hpp"
#include "room/AltoFrames.hpp"
#include "room/AltoGroup.hpp"
#include "room/AltoPortrait.hpp"
#include "room/DeviceState.hpp"
#include "room/DrawnBox.hpp"
#include "room/DrawnDevice.hpp"

#include <vector>


class DoverPlace {
private:
  static constexpr double WIDTH                     = 1987;
  static constexpr double HEIGHT                    = 1054;
  static constexpr double MONITOR_WIDTH             = 310;
  static constexpr double BODY_WIDTH                = 490;
  static constexpr double SHOWN                     = 0.29;
  static constexpr double GAP                       = 8;
  static constexpr double FOOT                      = 24;
  static constexpr double LARGE_NAME                = 12;
  static constexpr double SMALL_NAME                = 10;
  static constexpr double LARGE_FROM                = 0.45;
  static constexpr double NAME_WIDTH                = 48;
  static constexpr double WIRE                      = 2;
  static constexpr double HALO                      = 1;
  static constexpr double START_OF_THE_FOOT         = 390;
  static constexpr double MIDDLE_OF_THE_FOOT        = 980;
  static constexpr double MIDDLE_HEIGHT_OF_THE_FOOT = 890;

  AltoFrames   _alto;
  AltoPortrait _portrait;
  double       _unit;

  static double scaleIn(AltoPortrait portrait);

  double floorBehind() const;

  double floorBeside() const;

  bool isUnder() const;

  double partOfTheWay(double right, double width) const;

  PageRect frameBehind() const;

  double lastShown() const;

  PageRect nameIn(const PageRect& frame) const;

  static void addWire(const PageRect& wire, std::vector<DrawnBox>* boxes);

  void addWireTo(const PageRect& frame, std::vector<DrawnBox>* boxes) const;

public:
  DoverPlace(const AltoFrames& alto, AltoPortrait portrait);

  static AltoGroup behind(const PageSize& alto, const PageSize& withDevices, AltoPortrait portrait);

  static AltoGroup under(const PageSize& alto, const PageSize& withDevices);

  PageRect frame() const;

  PageRect besideTheAlto() const;

  DrawnDevice drawn(const AltoDevice& dover) const;

  std::vector<DrawnBox> boxes(DeviceState state) const;

};


#endif
