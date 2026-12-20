#ifndef RightPanelLayout_hpp
#define RightPanelLayout_hpp

#include "panels/PageRect.hpp"


class RightPanelLayout {
private:
  static constexpr double SPACING        = 8;
  static constexpr double RUNS_HEIGHT    = 44;
  static constexpr double PRINTER_HEIGHT = 200;

  const PageRect _area;

public:
  explicit RightPanelLayout(const PageRect& area);

  PageRect runsButtonFrame() const;

  PageRect infoFrame() const;

  PageRect printerFrame() const;

  PageRect infoFrameAbovePrinter() const;

};


#endif
