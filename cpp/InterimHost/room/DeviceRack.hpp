#ifndef DeviceRack_hpp
#define DeviceRack_hpp

#include "panels/PageRect.hpp"
#include "room/DeviceLetters.hpp"
#include "room/DeviceState.hpp"
#include "room/DrawnBox.hpp"
#include "room/DrawnDevice.hpp"

#include <string>
#include <vector>


class DeviceRack {
private:
  static constexpr double MONITOR_WIDTH     = 310;
  static constexpr double LEFT              = 1;
  static constexpr double WIDTH             = 88;
  static constexpr double WIDEST_IN_A_SHELF = 80;
  static constexpr double HEIGHT            = 322;
  static constexpr double GAP               = 6;
  static constexpr double SHELF             = 1.6;
  static constexpr double EDGE_OF_A_MONITOR = 10;
  static constexpr double LARGEST_NAME      = 12;
  static constexpr double ABOVE_A_NAME      = 1;
  static constexpr double MOST_FOR_NAMES    = 0.85;
  static constexpr double WIRE              = 2;
  static constexpr double HALO              = 1;
  static constexpr double WIRE_ABOVE        = 14;
  static constexpr double WIRE_IN_A_DEVICE  = 8;
  static constexpr double WIRE_IN_A_SHELF   = 2;
  static constexpr double INTO_THE_MONITOR  = 2;

  PageRect                _monitor;
  PageRect                _page;
  std::vector<AltoDevice> _devices;
  double                  _unit;
  DeviceLetters           _letters;
  double                  _scale;

  static double ownWidthOf(DeviceKind kind);

  double widthOf(const AltoDevice& device) const;

  double heightOf(const AltoDevice& device) const;

  double left() const;

  double bottom() const;

  double laneOfAName() const;

  DeviceLetters lettersThatFit() const;

  std::string longestName() const;

  PageRect nameUnder(const PageRect& frame, const std::string& name) const;

  double lane() const;

  double scaleThatFits() const;

  double heightOfAll() const;

  double leftOfTheWire() const;

  double topOfTheWire() const;

  std::vector<PageRect> placesOfTheWires() const;

  DrawnDevice placedOver(const AltoDevice& device, double floor) const;

public:
  DeviceRack(const PageRect& monitor, const std::vector<AltoDevice>& devices, const PageRect& page);

  bool isFurniture() const;

  std::vector<DrawnDevice> devices() const;

  std::vector<DrawnBox> wires() const;

  std::vector<DrawnBox> boxes(DeviceState state) const;

};


#endif
