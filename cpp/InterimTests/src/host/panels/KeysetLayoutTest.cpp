#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/KeysetLayout.hpp"


static const KeysetLayout LAYOUT(PageRect(0, 0, 276, 1000));

TEST_CASE("KeysetLayout puts the five keyset keys side by side, from key 0 at the left to key 4 at the right, as tall as the area, 8 apart") {
  CHECK(LAYOUT.frameOf(KeysetKey::KEY_0) == PageRect(8, 8, 45.6, 984));
  CHECK(LAYOUT.frameOf(KeysetKey::KEY_1).minX() == doctest::Approx(61.6));
  CHECK(LAYOUT.frameOf(KeysetKey::KEY_4).minX() == doctest::Approx(222.4));
  CHECK(LAYOUT.frameOf(KeysetKey::KEY_4).maxX() == doctest::Approx(268));
}

TEST_CASE("KeysetLayout places the keys in an area anywhere in its view") {
  const KeysetLayout layout(PageRect(24, 100, 276, 1000));
  CHECK(layout.frameOf(KeysetKey::KEY_0) == PageRect(32, 108, 45.6, 984));
}

TEST_CASE("KeysetLayout finds the key under a point") {
  CHECK(LAYOUT.keyAt(PagePoint(30, 500)) == KeysetKey::KEY_0);
  CHECK(LAYOUT.keyAt(PagePoint(140, 20)) == KeysetKey::KEY_2);
  CHECK(LAYOUT.keyAt(PagePoint(250, 980)) == KeysetKey::KEY_4);
}

TEST_CASE("KeysetLayout finds no key in the gaps between the keys or out of its area") {
  CHECK_FALSE(LAYOUT.keyAt(PagePoint(57, 500)).has_value());
  CHECK_FALSE(LAYOUT.keyAt(PagePoint(30, 4)).has_value());
  CHECK_FALSE(LAYOUT.keyAt(PagePoint(300, 500)).has_value());
}
