#ifndef PanelPartsLayout_hpp
#define PanelPartsLayout_hpp

#include "panels/PageRect.hpp"
#include "panels/PanelPart.hpp"

#include <cstddef>


class PanelPartsLayout {
private:
  static constexpr double LEAST_HELP            = 200;
  static constexpr double PANEL_HEIGHTS_OF_DESCRIPTION = 2.5;
  static constexpr int    PARTS                 = 3;

  const PageRect  _area;
  const PanelPart _description;
  const PanelPart _help;
  const PanelPart _usingInterim;

  bool hasAHelpOpen() const;

  double heightForDescriptionAndHelp() const;

  double mostDescription() const;

  bool leavesTooLittleHelp() const;

  PanelPart shownDescription() const;

  PanelPart shownHelp(const PanelPart& help) const;

  PageRect frame(size_t part) const;

public:
  PanelPartsLayout(const PageRect& area, const PanelPart& description, const PanelPart& help, const PanelPart& usingInterim);

  PageRect descriptionFrame() const;

  PageRect helpFrame() const;

  PageRect usingInterimFrame() const;

  double bottom() const;

  bool isLongerThanItsArea() const;

};


#endif
