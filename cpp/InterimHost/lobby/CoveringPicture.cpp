#include "CoveringPicture.hpp"

#include <algorithm>


PageRect CoveringPicture::frameIn(const PageSize& area, const PageSize& picture) {
  const double scale = std::max(area.width() / picture.width(), area.height() / picture.height());
  const double width = picture.width() * scale;
  return PageRect((area.width() - width) / 2, 0, width, picture.height() * scale);
}
