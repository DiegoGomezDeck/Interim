#include "SetupLayout.hpp"

#include "panels/EdgePanels.hpp"

#include <algorithm>


SetupLayout::SetupLayout(const PageSize& panel, bool hasBack, bool hasStart, double bannerText, double settings) :
  _panel(panel),
  _hasBack(hasBack),
  _hasStart(hasStart),
  _bannerText(bannerText),
  _settings(settings)
{
}

double SetupLayout::innerWidth() const {
  return _panel.width() - MARGIN;
}

double SetupLayout::textsHeight() const {
  return TITLE_HEIGHT + LINE_HEIGHT + (_hasStart ? LINE_HEIGHT : 0);
}

double SetupLayout::headerHeight() const {
  return std::max(LOWEST_HEADER, textsHeight() + 2 * HEADER_PADDING);
}

double SetupLayout::goHeight() const {
  return _panel.height() <= LOW_PANEL ? LOW_GO_HEIGHT : GO_HEIGHT;
}

double SetupLayout::footHeight() const {
  return FOOT_TOP + SKIP_HEIGHT + GO_GAP + goHeight() + BOTTOM;
}

PageRect SetupLayout::asWideAsThePanel(double top, double height) const {
  return PageRect(-EdgePanels::OVERLAY_GRIP, top, _panel.width() + EdgePanels::OVERLAY_GRIP, height);
}

PageRect SetupLayout::headerFrame() const {
  return asWideAsThePanel(0, headerHeight());
}

PageRect SetupLayout::backFrame() const {
  return PageRect(0, (headerHeight() - BACK_HEIGHT) / 2, _hasBack ? BACK_WIDTH : 0, BACK_HEIGHT);
}

PageRect SetupLayout::textAt(double top, double height) const {
  const double left = _hasBack ? backFrame().maxX() + BACK_GAP : MARGIN;
  return PageRect(left, top, innerWidth() - left, height);
}

PageRect SetupLayout::titleFrame() const {
  return textAt((headerHeight() - textsHeight()) / 2, TITLE_HEIGHT);
}

PageRect SetupLayout::roomFrame() const {
  return textAt(titleFrame().maxY(), LINE_HEIGHT);
}

PageRect SetupLayout::startFrame() const {
  return textAt(roomFrame().maxY(), _hasStart ? LINE_HEIGHT : 0);
}

PageRect SetupLayout::scrollFrame() const {
  return PageRect(0, headerHeight(), _panel.width(), _panel.height() - headerHeight() - footHeight());
}

PageRect SetupLayout::bannerFrame() const {
  return PageRect(0, MARGIN, innerWidth(), _bannerText > 0 ? takeFrame().maxY() + BANNER_PADDING : 0);
}

PageRect SetupLayout::bannerTextFrame() const {
  return PageRect(PADDING, BANNER_PADDING, innerWidth() - 2 * PADDING, _bannerText);
}

PageRect SetupLayout::takeFrame() const {
  return PageRect(PADDING, bannerTextFrame().maxY() + OVER_THE_BUTTON, innerWidth() - 2 * PADDING, TAKE_HEIGHT);
}

PageRect SetupLayout::boxFrame() const {
  const double top = _bannerText > 0 ? bannerFrame().maxY() + MARGIN : MARGIN;
  return PageRect(0, top, innerWidth(), settingsFrame().maxY());
}

PageRect SetupLayout::boxTitleFrame() const {
  return PageRect(0, 0, innerWidth(), BOX_TITLE_HEIGHT);
}

PageRect SetupLayout::settingsFrame() const {
  return PageRect(0, BOX_TITLE_HEIGHT, innerWidth(), _settings);
}

double SetupLayout::contentHeight() const {
  return boxFrame().maxY() + MARGIN;
}

PageRect SetupLayout::footFrame() const {
  return asWideAsThePanel(_panel.height() - footHeight(), footHeight());
}

PageRect SetupLayout::skipFrame() const {
  return PageRect(PADDING, footFrame().minY() + FOOT_TOP, innerWidth() - 2 * PADDING, SKIP_HEIGHT);
}

PageRect SetupLayout::goFrame() const {
  return PageRect(0, skipFrame().maxY() + GO_GAP, innerWidth(), goHeight());
}
