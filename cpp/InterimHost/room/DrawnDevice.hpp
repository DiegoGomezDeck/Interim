#ifndef DrawnDevice_hpp
#define DrawnDevice_hpp

#include "panels/PageRect.hpp"
#include "room/AltoDevice.hpp"


class DrawnDevice {
private:
  static constexpr double NAME_PADDING = 4;

  AltoDevice _device;
  PageRect   _frame;
  PageRect   _name;
  bool       _hasNamePlate;

public:
  DrawnDevice(const AltoDevice& device, const PageRect& frame, const PageRect& name, bool hasNamePlate);

  static double nameHeightFor(double nameSize);

  static DrawnDevice unnamed(const AltoDevice& device, const PageRect& frame);

  const AltoDevice& device() const;

  const PageRect& frame() const;

  bool hasName() const;

  const PageRect& name() const;

  double nameSize() const;

  bool hasNamePlate() const;

};


#endif
