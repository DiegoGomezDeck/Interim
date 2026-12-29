#ifndef DeviceRack_hpp
#define DeviceRack_hpp

#include "panels/PageRect.hpp"
#include "room/DrawnBox.hpp"
#include "room/DrawnDevice.hpp"

#include <vector>


class DeviceRack {
private:
  static constexpr double MONITOR_WIDTH     = 310;
  static constexpr double GAP               = 6;
  static constexpr double WIDTH             = 158;
  static constexpr double WIDEST_DEVICE     = 146;
  static constexpr double HEIGHT            = 389;
  static constexpr double SHELF             = 1.6;
  static constexpr double LARGE_NAME        = 12;
  static constexpr double SMALL_NAME        = 10;
  static constexpr double LARGE_FROM        = 0.6;
  static constexpr double NAME_LANE         = 7;
  static constexpr double WIDTH_OF_A_LETTER = 0.56;
  static constexpr double SIDES_OF_A_NAME   = 10;
  static constexpr double LEAST_NAMED_SCALE = 0.55;

  PageRect                _monitor;
  std::vector<AltoDevice> _devices;
  double                  _unit;
  double                  _nameSize;
  bool                    _isNamed;
  double                  _scale;

  static double widthOf(DeviceKind kind);

  double heightOf(const AltoDevice& device) const;

  double left() const;

  double bottom() const;

  double laneFor(bool isNamed) const;

  double scaleFor(bool isNamed) const;

  bool namesFit() const;

  double heightOfAll() const;

  DrawnDevice placedOver(const AltoDevice& device, double floor) const;

  void addWire(const DrawnDevice& device, std::vector<DrawnBox>* boxes) const;

public:
  DeviceRack(const PageRect& monitor, const std::vector<AltoDevice>& devices);

  bool isFurniture() const;

  std::vector<DrawnDevice> devices() const;

  std::vector<DrawnBox> boxes() const;

};


#endif
