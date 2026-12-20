#include "PageOrientation.hpp"

#include "panels/LandscapeOrientation.hpp"
#include "panels/PortraitOrientation.hpp"


static const PortraitOrientation  PORTRAIT;
static const LandscapeOrientation LANDSCAPE;

const PageOrientation& PageOrientation::of(const PageSize& page) {
  if (page.width() > page.height()) {
    return LANDSCAPE;
  }
  return PORTRAIT;
}
