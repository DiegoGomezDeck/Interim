#include "../panels/GeometryPrinting.hpp"
#include "lobby/CoveringPicture.hpp"

#include "doctest.h"


TEST_CASE("CoveringPicture covers an area with a taller picture from its top, so the bottom is what does not show") {
  CHECK(CoveringPicture::frameIn(PageSize(320, 240), PageSize(640, 960)) == PageRect(0, 0, 320, 480));
}

TEST_CASE("CoveringPicture covers an area with a wider picture by its middle") {
  CHECK(CoveringPicture::frameIn(PageSize(72, 96), PageSize(200, 100)) == PageRect(-60, 0, 192, 96));
}
