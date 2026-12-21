#include "NoThumbnailStrip.hpp"


PageRect NoThumbnailStrip::focusAreaOf(const PageRect& page, double) const {
  return page;
}

PageRect NoThumbnailStrip::stripOf(const PageRect& page) const {
  return PageRect(page.maxX(), page.maxY(), 0, 0);
}
