#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/KeysetLayout.hpp"


static const KeysetLayout LAYOUT(PageRect(0, 0, 276, 1000));

TEST_CASE("KeysetLayout puts the five keyset keys side by side, from key 0 at the left to key 4 at the right, as tall as the area under the button that closes it, 8 apart") {
  CHECK(LAYOUT.frameOf(KeysetKey::KEY_0) == PageRect(8, 60, 45.6, 932));
  CHECK(LAYOUT.frameOf(KeysetKey::KEY_1).minX() == doctest::Approx(61.6));
  CHECK(LAYOUT.frameOf(KeysetKey::KEY_4).minX() == doctest::Approx(222.4));
  CHECK(LAYOUT.frameOf(KeysetKey::KEY_4).maxX() == doctest::Approx(268));
}

TEST_CASE("KeysetLayout puts the button that closes the keyset at the top left of its area, over the keys") {
  CHECK(LAYOUT.closeFrame() == PageRect(8, 8, 44, 44));
  CHECK(KeysetLayout(PageRect(24, 100, 276, 1000)).closeFrame() == PageRect(32, 108, 44, 44));
}

TEST_CASE("KeysetLayout places the keys in an area anywhere in its view") {
  const KeysetLayout layout(PageRect(24, 100, 276, 1000));
  CHECK(layout.frameOf(KeysetKey::KEY_0) == PageRect(32, 160, 45.6, 932));
}

TEST_CASE("KeysetLayout finds the key under a point") {
  CHECK(LAYOUT.keyAt(PagePoint(30, 500)) == KeysetKey::KEY_0);
  CHECK(LAYOUT.keyAt(PagePoint(140, 70)) == KeysetKey::KEY_2);
  CHECK(LAYOUT.keyAt(PagePoint(250, 980)) == KeysetKey::KEY_4);
}

TEST_CASE("KeysetLayout finds no key in the gaps between the keys, over them or out of its area") {
  CHECK_FALSE(LAYOUT.keyAt(PagePoint(57, 500)).has_value());
  CHECK_FALSE(LAYOUT.keyAt(PagePoint(30, 30)).has_value());
  CHECK_FALSE(LAYOUT.keyAt(PagePoint(300, 500)).has_value());
}
