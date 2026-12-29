#include "TrackpadPageLayout.hpp"


TrackpadPageLayout::TrackpadPageLayout(const PageRect& page, bool hasMouseButtons) :
  _page(page),
  _hasMouseButtons(hasMouseButtons)
{
}

double TrackpadPageLayout::rowTop() const {
  return _page.maxY() - (MARGIN - SPACING) - ROW_HEIGHT;
}

double TrackpadPageLayout::trackpadBottom() const {
  return _hasMouseButtons ? rowTop() - GAP : _page.maxY() - MARGIN;
}

PageRect TrackpadPageLayout::trackpadFrame() const {
  const double top = _page.minY() + MARGIN;
  return PageRect(_page.minX() + MARGIN, top, _page.width() - 2 * MARGIN, trackpadBottom() - top);
}

PageRect TrackpadPageLayout::mouseButtonsFrame() const {
  const double left = _page.minX() + MARGIN - SPACING;
  return PageRect(left, rowTop(), panelButtonFrame().minX() - SPACING - left, ROW_HEIGHT);
}

PageRect TrackpadPageLayout::panelButtonFrame() const {
  if (_hasMouseButtons) {
    return PageRect(_page.maxX() - MARGIN - PANEL_BUTTON, rowTop() + (ROW_HEIGHT - PANEL_BUTTON) / 2, PANEL_BUTTON, PANEL_BUTTON);
  }
  const PageRect trackpad = trackpadFrame();
  return PageRect(trackpad.maxX() - GAP - PANEL_BUTTON, trackpad.maxY() - GAP - PANEL_BUTTON, PANEL_BUTTON, PANEL_BUTTON);
}
