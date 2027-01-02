#include "PanelPartsLayout.hpp"

#include "panels/PartsStack.hpp"

#include <algorithm>


PanelPartsLayout::PanelPartsLayout(const PageRect& area, const PanelPart& description, const PanelPart& help, const PanelPart& usingInterim) :
  _area(area),
  _description(description),
  _help(help),
  _usingInterim(usingInterim)
{
}

bool PanelPartsLayout::hasAHelpOpen() const {
  return _help.isOpen() || _usingInterim.isOpen();
}

double PanelPartsLayout::heightForDescriptionAndHelp() const {
  return _area.height() - (PARTS - 1) * PartsStack::GAP - PARTS * PanelPart::titleHeight();
}

double PanelPartsLayout::mostDescription() const {
  return _area.height() / PANEL_HEIGHTS_OF_DESCRIPTION - PanelPart::titleHeight();
}

bool PanelPartsLayout::leavesTooLittleHelp() const {
  return heightForDescriptionAndHelp() - std::min(_description.shownHeight(), mostDescription()) < LEAST_HELP;
}

PanelPart PanelPartsLayout::shownDescription() const {
  const bool isWhole = !_description.isOpen() || !hasAHelpOpen() || leavesTooLittleHelp();
  return isWhole ? _description : PanelPart::open(std::min(_description.shownHeight(), mostDescription()));
}

PanelPart PanelPartsLayout::shownHelp(const PanelPart& help) const {
  if (!help.isOpen()) {
    return help;
  }
  return PanelPart::open(leavesTooLittleHelp() ? std::max(help.shownHeight(), LEAST_HELP) : heightForDescriptionAndHelp() - shownDescription().shownHeight());
}

PageRect PanelPartsLayout::frame(size_t part) const {
  const PageRect frame = PartsStack(_area.width(), { shownDescription(), shownHelp(_help), shownHelp(_usingInterim) }).frame(part);
  return PageRect(_area.minX(), _area.minY() + frame.minY(), frame.width(), frame.height());
}

PageRect PanelPartsLayout::descriptionFrame() const {
  return frame(0);
}

PageRect PanelPartsLayout::helpFrame() const {
  return frame(1);
}

PageRect PanelPartsLayout::usingInterimFrame() const {
  return frame(2);
}

double PanelPartsLayout::bottom() const {
  return usingInterimFrame().maxY();
}

bool PanelPartsLayout::isLongerThanItsArea() const {
  return hasAHelpOpen() ? leavesTooLittleHelp() : bottom() > _area.maxY();
}
