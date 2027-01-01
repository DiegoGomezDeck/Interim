#ifndef DrawnDevice_hpp
#define DrawnDevice_hpp

#include "panels/PageRect.hpp"
#include "room/AltoDevice.hpp"
#include "room/PackLabel.hpp"


class DrawnDevice {
private:
  static constexpr double NAME_PADDING = 4;
  static constexpr double LARGEST_NAME = 12;
  static constexpr double HALF_MARGIN  = 4;

  AltoDevice _device;
  PageRect   _frame;
  PageRect   _name;
  PackLabel  _pack;

public:
  DrawnDevice(const AltoDevice& device, const PageRect& frame, const PageRect& name);

  DrawnDevice(const AltoDevice& device, const PageRect& frame, const PageRect& name, const PackLabel& pack);

  static double nameHeightFor(double nameSize);

  static DrawnDevice namedInside(const AltoDevice& device, const PageRect& frame);

  const AltoDevice& device() const;

  const PageRect& frame() const;

  const PageRect& name() const;

  const PackLabel& pack() const;

  PageRect withItsName() const;

  double nameSize() const;

};


#endif
