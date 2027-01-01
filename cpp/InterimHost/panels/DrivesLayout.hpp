#ifndef DrivesLayout_hpp
#define DrivesLayout_hpp

#include "panels/PageRect.hpp"


class DrivesLayout {
private:
  static constexpr int    DRIVES      = 2;
  static constexpr double SIDE        = 14;
  static constexpr double VALUES_LEFT = 68;
  static constexpr double TEXT        = 20;
  static constexpr double TEXT_GAP    = 6;
  static constexpr double BUTTON      = 44;
  static constexpr double BUTTON_GAP  = 8;
  static constexpr double DRIVE_GAP   = 12;
  static constexpr double BOTTOM      = 14;

  const double _width;
  const double _noteHeight;

  static double topOf(int drive);

public:
  DrivesLayout(double width, double noteHeight);

  static double textWidthIn(double width);

  double height() const;

  PageRect labelFrame(int drive) const;

  PageRect packFrame(int drive) const;

  PageRect firstButtonFrame(int drive, double buttonWidth) const;

  PageRect buttonFrameAfter(const PageRect& button, double buttonWidth) const;

  PageRect noteFrame() const;

};


#endif
