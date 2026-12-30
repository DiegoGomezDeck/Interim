#ifndef DeviceRack_hpp
#define DeviceRack_hpp

#include "panels/PageRect.hpp"
#include "room/DrawnBox.hpp"
#include "room/DrawnDevice.hpp"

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

  PageRect                _monitor;
  std::vector<AltoDevice> _devices;
  double                  _unit;
  double                  _scale;

  static double ownWidthOf(DeviceKind kind);

  double widthOf(const AltoDevice& device) const;

  double heightOf(const AltoDevice& device) const;

  double left() const;

  double bottom() const;

  double lane() const;

  double scaleThatFits() const;

  double heightOfAll() const;

  DrawnDevice placedOver(const AltoDevice& device, double floor) const;

public:
  DeviceRack(const PageRect& monitor, const std::vector<AltoDevice>& devices);

  bool isFurniture() const;

  std::vector<DrawnDevice> devices() const;

  std::vector<DrawnBox> boxes() const;

};


#endif
