#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/PartsStack.hpp"


TEST_CASE("PartsStack puts its parts one under the other, eight points apart, a folded one as tall as its title and an open one with what it shows") {
  const PartsStack stack(377, { PanelPart::open(200), PanelPart::folded(), PanelPart::open(50) });
  CHECK(stack.frame(0) == PageRect(0, 0, 377, 244));
  CHECK(stack.frame(1) == PageRect(0, 252, 377, 44));
  CHECK(stack.frame(2) == PageRect(0, 304, 377, 94));
  CHECK(stack.height() == 398);
}

TEST_CASE("PartsStack with no parts takes no height") {
  CHECK(PartsStack(377, {}).height() == 0);
}
