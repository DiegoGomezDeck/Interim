#ifndef DrawnDevice_hpp
#define DrawnDevice_hpp

#include "panels/PageRect.hpp"
#include "room/AltoDevice.hpp"


class DrawnDevice {
private:
  static constexpr double NAME_PADDING = 4;
  static constexpr double LARGEST_NAME = 12;

  AltoDevice _device;
  PageRect   _frame;
  PageRect   _name;

public:
  DrawnDevice(const AltoDevice& device, const PageRect& frame, const PageRect& name);

  static double nameHeightFor(double nameSize);

  static DrawnDevice namedInside(const AltoDevice& device, const PageRect& frame);

  const AltoDevice& device() const;

  const PageRect& frame() const;

  const PageRect& name() const;

  PageRect withItsName() const;

  double nameSize() const;

};


#endif
