#include "panels/PageAboveKeyboard.hpp"

#include "doctest.h"


static const PageRect IPAD_PORTRAIT(0, 24, 834, 1150);
static const PageRect IPHONE_LANDSCAPE(59, 0, 734, 372);

TEST_CASE("PageAboveKeyboard is the page the keyboard leaves free when that is at least four tenths of its height") {
  const PageRect free(300, 24, 534, 870);
  CHECK(PageAboveKeyboard::of(IPAD_PORTRAIT, free) == free);
}

TEST_CASE("PageAboveKeyboard lets the keyboard cover the page when it leaves less, beside the keyset all the same") {
  CHECK(PageAboveKeyboard::of(IPHONE_LANDSCAPE, PageRect(236, 0, 557, 136)) == PageRect(236, 0, 557, 372));
}

TEST_CASE("PageAboveKeyboard lets the keyboard cover the page when it leaves less than 250 points, as the low keyboard of an iPhone in landscape") {
  const PageRect page(62, 0, 832, 440);
  CHECK(PageAboveKeyboard::of(page, PageRect(62, 0, 832, 240)) == page);
  CHECK(PageAboveKeyboard::of(page, PageRect(62, 0, 832, 250)) == PageRect(62, 0, 832, 250));
}
