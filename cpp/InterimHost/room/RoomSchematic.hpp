#ifndef RoomSchematic_hpp
#define RoomSchematic_hpp

#include "panels/PageRect.hpp"
#include "room/DrawnBox.hpp"
#include "room/PlacedDevice.hpp"
#include "room/RoomWiring.hpp"
#include "room/ScreenPlacement.hpp"

#include <vector>


class RoomSchematic {
private:
  static constexpr double MARGIN             = 3;
  static constexpr double CABLE              = 4;
  static constexpr double CABLE_ABOVE        = 10;
  static constexpr double DROP               = 2;
  static constexpr double TRANSCEIVER        = 12;
  static constexpr double TRANSCEIVER_CORNER = 3;
  static constexpr double TERMINATOR         = 16;
  static constexpr double DEVICE_CORNER      = 8;
  static constexpr double HALO               = 1;
  static constexpr double EDGE               = 2;
  static constexpr double NAME_WIDTH         = 70;
  static constexpr double NAME_HEIGHT        = 16;
  static constexpr double NAME_GAP           = 3;
  static const int        INK                = 0x121417;
  static const int        WHITE              = 0xffffff;

  const PageRect        _page;
  const ScreenPlacement _placement;
  const RoomWiring      _wiring;

  double cableOver(int machine) const;

  std::vector<double> cableHeights() const;

  std::vector<int> machinesOnTheCable() const;

  PageRect terminatorAt(double left, double cableHeight) const;

  std::vector<PageRect> cableWithItsTerminators() const;

  static DrawnBox haloOf(const PageRect& rect, double corner);

  static void addLines(const std::vector<PageRect>& lines, std::vector<DrawnBox>* boxes);

  static void addEdged(const PageRect& rect, double corner, std::vector<DrawnBox>* boxes);

public:
  RoomSchematic(const PageRect& page, const ScreenPlacement& placement, const RoomWiring& wiring);

  std::vector<PageRect> cable() const;

  std::vector<PageRect> cableName() const;

  std::vector<PageRect> drops() const;

  std::vector<PageRect> transceivers() const;

  std::vector<PageRect> terminators() const;

  std::vector<PlacedDevice> devices() const;

  std::vector<DrawnBox> boxes() const;

  bool reaches(const PageRect& place) const;

};


#endif
