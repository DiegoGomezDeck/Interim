#ifndef RightPanelLayout_hpp
#define RightPanelLayout_hpp

#include "panels/PageRect.hpp"


class RightPanelLayout {
private:
  static constexpr double SPACING        = 8;
  static constexpr double BUTTON_HEIGHT  = 44;
  static constexpr double PRINTER_HEIGHT = 200;

  const PageRect _area;
  const int      _buttons;

  RightPanelLayout(const PageRect& area, int buttons);

  PageRect buttonFrame(int button) const;

public:
  explicit RightPanelLayout(const PageRect& area);

  static RightPanelLayout withOverviewButton(const PageRect& area);

  PageRect lobbyButtonFrame() const;

  PageRect saveButtonFrame() const;

  PageRect overviewButtonFrame() const;

  PageRect infoFrame() const;

  PageRect printerFrame() const;

  PageRect infoFrameAbovePrinter() const;

};


#endif
