#include "PanelPartsLayout.hpp"

#include "panels/PartsStack.hpp"

#include <algorithm>


PanelPartsLayout::PanelPartsLayout(const PageRect& area, const PanelPart& appearance, const PanelPart& info, const PanelPart& help, const PanelPart& usingInterim) :
  _area(area),
  _appearance(appearance),
  _info(info),
  _help(help),
  _usingInterim(usingInterim)
{
}

bool PanelPartsLayout::hasAHelpOpen() const {
  return _help.isOpen() || _usingInterim.isOpen();
}

double PanelPartsLayout::heightForInfoAndHelp() const {
  return _area.height() - (PARTS - 1) * PartsStack::GAP - PARTS * PanelPart::titleHeight() - _appearance.shownHeight();
}

double PanelPartsLayout::mostInfo() const {
  return _area.height() / PANEL_HEIGHTS_OF_INFO - PanelPart::titleHeight();
}

bool PanelPartsLayout::leavesTooLittleHelp() const {
  return heightForInfoAndHelp() - std::min(_info.shownHeight(), mostInfo()) < LEAST_HELP;
}

PanelPart PanelPartsLayout::shownInfo() const {
  const bool isWhole = !_info.isOpen() || !hasAHelpOpen() || leavesTooLittleHelp();
  return isWhole ? _info : PanelPart::open(std::min(_info.shownHeight(), mostInfo()));
}

PanelPart PanelPartsLayout::shownHelp(const PanelPart& help) const {
  if (!help.isOpen()) {
    return help;
  }
  return PanelPart::open(leavesTooLittleHelp() ? std::max(help.shownHeight(), LEAST_HELP) : heightForInfoAndHelp() - shownInfo().shownHeight());
}

PageRect PanelPartsLayout::frame(size_t part) const {
  const PageRect frame = PartsStack(_area.width(), { _appearance, shownInfo(), shownHelp(_help), shownHelp(_usingInterim) }).frame(part);
  return PageRect(_area.minX(), _area.minY() + frame.minY(), frame.width(), frame.height());
}

PageRect PanelPartsLayout::appearanceFrame() const {
  return frame(0);
}

PageRect PanelPartsLayout::infoFrame() const {
  return frame(1);
}

PageRect PanelPartsLayout::helpFrame() const {
  return frame(2);
}

PageRect PanelPartsLayout::usingInterimFrame() const {
  return frame(3);
}

double PanelPartsLayout::bottom() const {
  return usingInterimFrame().maxY();
}

bool PanelPartsLayout::isLongerThanItsArea() const {
  return hasAHelpOpen() ? leavesTooLittleHelp() : bottom() > _area.maxY();
}
