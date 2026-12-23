#ifndef PanelPartsLayout_hpp
#define PanelPartsLayout_hpp

#include "panels/PageRect.hpp"


class PanelPartsLayout {
private:
  static constexpr double TITLE_HEIGHT          = 44;
  static constexpr double PANEL_HEIGHTS_OF_INFO = 2.5;

  const PageRect _area;
  const bool     _infoOpen;
  const bool     _helpOpen;

  double partsHeight() const;

  double infoHeight() const;

  double helpHeight() const;

  PageRect strip(double top, double height) const;

public:
  PanelPartsLayout(const PageRect& area, bool infoOpen, bool helpOpen);

  PageRect infoTitleFrame() const;

  PageRect infoFrame() const;

  PageRect helpTitleFrame() const;

  PageRect helpFrame() const;

};


#endif
