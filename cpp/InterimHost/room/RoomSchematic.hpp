#ifndef RoomSchematic_hpp
#define RoomSchematic_hpp

#include "panels/PageRect.hpp"
#include "room/CableLevels.hpp"
#include "room/CableRoute.hpp"
#include "room/DeviceLight.hpp"
#include "room/HelpPlace.hpp"
#include "room/DrawnBox.hpp"
#include "room/PlacedDevice.hpp"
#include "room/PrintedSheets.hpp"
#include "room/RoomWiring.hpp"
#include "room/ScreenPlacement.hpp"

#include <vector>


class RoomSchematic {
private:
  static constexpr double MARGIN             = 3;
  static constexpr double CABLE              = 4;
  static constexpr double INSULATION         = 1;
  static constexpr double CABLE_ABOVE        = 10;
  static constexpr double PAST_THE_ALTO      = 8;
  static constexpr double OFF_THE_ONE_BESIDE = 2;
  static constexpr double DROP               = 2;
  static constexpr double TRANSCEIVER        = 12;
  static constexpr double TRANSCEIVER_CORNER = 3;
  static constexpr double TRANSCEIVER_LAMP   = 8;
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
  const CableLevels     _levels;

  std::vector<int> machinesShown() const;

  std::vector<std::vector<int>> machinesByRow() const;

  bool hasTheCableBelow() const;

  double cableOver(int machine) const;

  double startOf(int machine) const;

  double endOf(int machine) const;

  double startForItsName() const;

  PageRect firstTransceiver() const;

  double insideThePage(double x) const;

  std::vector<PageRect> cableRows() const;

  PageRect aroundTheAltos() const;

  CableRoute route() const;

  std::vector<int> machinesOnTheCable() const;

  PageRect transceiverOf(int machine) const;

  std::vector<PageRect> cableWithItsTerminators() const;

  std::vector<PlacedDevice> devicesOf(int machine) const;

  std::vector<PageRect> coversOfTheWaves() const;

  static PageRect grown(const PageRect& rect, double by);

  static std::vector<PageRect> uncovered(const std::vector<PageRect>& lines, const PageRect& cover);

  static DrawnBox haloOf(const PageRect& rect, double corner);

  static void addLines(const std::vector<PageRect>& lines, std::vector<DrawnBox>* boxes);

  static void addEdged(const PageRect& rect, double corner, std::vector<DrawnBox>* boxes);

public:
  RoomSchematic(const PageRect& page, const ScreenPlacement& placement, const RoomWiring& wiring);

  std::vector<PageRect> cable() const;

  std::vector<PageRect> signalLine() const;

  std::vector<PageRect> cableName() const;

  std::vector<PageRect> drops() const;

  std::vector<PageRect> transceivers() const;

  std::vector<PageRect> terminators() const;

  std::vector<PlacedDevice> devices() const;

  std::vector<DrawnBox> boxes() const;

  std::vector<DeviceLight> lights() const;

  std::vector<DeviceLight> transceiverLights() const;

  std::vector<HelpPlace> helpPlaces() const;

  std::vector<PrintedSheets> printedSheets() const;

  bool reaches(const PageRect& place) const;

};


#endif
