#ifndef PlacedDevice_hpp
#define PlacedDevice_hpp

#include "panels/PageRect.hpp"
#include "room/AltoDevice.hpp"
#include "room/AltoFrames.hpp"


class PlacedDevice {
private:
  static constexpr double LEAD        = 12;
  static constexpr double WIRE        = 2;
  static constexpr double ICON        = 36;
  static constexpr double NAME_HEIGHT = 16;
  static constexpr double NAME_GAP    = 2;
  static constexpr double NAME_SIZE   = 12;
  static constexpr double LAMP        = 12;
  static constexpr double WIDEST_SLOT = 112;
  static constexpr double LEAST_SLOT  = 92;
  static constexpr double SLOT_BESIDE = 48;

  AltoDevice _device;
  PagePoint  _plug;
  double     _lead;
  double     _slot;
  bool       _isBeside;

public:
  PlacedDevice(const AltoDevice& device, const AltoFrames& alto, int place, int devices, bool isBeside);

  const AltoDevice& device() const;

  bool hasName() const;

  PageRect wire() const;

  PageRect icon() const;

  PageRect name() const;

  PageRect lamp() const;

  PageRect plate() const;

  PageRect frame() const;

};


#endif
