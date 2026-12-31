#ifndef PanelPartsLayout_hpp
#define PanelPartsLayout_hpp

#include "panels/PageRect.hpp"
#include "panels/PanelPart.hpp"

#include <cstddef>


class PanelPartsLayout {
private:
  static constexpr double LEAST_HELP            = 200;
  static constexpr double PANEL_HEIGHTS_OF_INFO = 2.5;
  static constexpr int    PARTS                 = 4;

  const PageRect  _area;
  const PanelPart _appearance;
  const PanelPart _info;
  const PanelPart _help;
  const PanelPart _usingInterim;

  bool hasAHelpOpen() const;

  double heightForInfoAndHelp() const;

  double mostInfo() const;

  bool leavesTooLittleHelp() const;

  PanelPart shownInfo() const;

  PanelPart shownHelp(const PanelPart& help) const;

  PageRect frame(size_t part) const;

public:
  PanelPartsLayout(const PageRect& area, const PanelPart& appearance, const PanelPart& info, const PanelPart& help, const PanelPart& usingInterim);

  PageRect appearanceFrame() const;

  PageRect infoFrame() const;

  PageRect helpFrame() const;

  PageRect usingInterimFrame() const;

  double bottom() const;

  bool isLongerThanItsArea() const;

};


#endif
