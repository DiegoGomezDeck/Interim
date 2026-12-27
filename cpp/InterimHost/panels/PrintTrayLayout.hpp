#ifndef PrintTrayLayout_hpp
#define PrintTrayLayout_hpp

#include "panels/PageRect.hpp"


class PrintTrayLayout {
private:
  static constexpr double SIDE   = 14;
  static constexpr double MARGIN = 12;
  static constexpr double SHEET  = 110;
  static constexpr double GAP    = 8;
  static constexpr double BUTTON = 44;

  const double _width;

  static double shareTop();

public:
  explicit PrintTrayLayout(double width);

  static double height();

  PageRect sheetsFrame() const;

  PageRect sheetFrame(int sheet, double widthPerHeight) const;

  PageRect shareFrame(double buttonWidth) const;

};


#endif
