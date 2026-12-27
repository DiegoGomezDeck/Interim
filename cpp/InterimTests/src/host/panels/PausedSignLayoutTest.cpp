#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/PausedSignLayout.hpp"


static const PageSize SIGN(180, 116);

TEST_CASE("PausedSignLayout centers the sign in what the open panels leave uncovered") {
  const PausedSignLayout layout(PageRect(20, 100, 400, 1000), SIGN);
  CHECK(layout.fits());
  CHECK(layout.frame() == PageRect(130, 542, 180, 116));
}

TEST_CASE("PausedSignLayout does not fit where the panels leave less than the whole sign") {
  CHECK(PausedSignLayout(PageRect(0, 0, 180, 116), SIGN).fits());
  CHECK_FALSE(PausedSignLayout(PageRect(0, 0, 179, 800), SIGN).fits());
  CHECK_FALSE(PausedSignLayout(PageRect(0, 0, 800, 115), SIGN).fits());
}
