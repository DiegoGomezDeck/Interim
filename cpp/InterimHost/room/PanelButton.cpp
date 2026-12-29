#include "PanelButton.hpp"


PanelButton::PanelButton(const PageRect& page) :
  _page(page)
{
}

PageRect PanelButton::frame() const {
  return PageRect(_page.maxX() - MARGIN - SIZE, _page.maxY() - MARGIN - SIZE, SIZE, SIZE);
}

PageRect PanelButton::pageAbove() const {
  return PageRect(_page.minX(), _page.minY(), _page.width(), frame().minY() - _page.minY());
}

PageRect PanelButton::pageBeside() const {
  return PageRect(_page.minX(), _page.minY(), frame().minX() - _page.minX(), _page.height());
}
