#include "../panels/GeometryPrinting.hpp"
#include "lobby/WrappedRows.hpp"

#include "doctest.h"


TEST_CASE("WrappedRows puts what does not fit beside the one before at the left of the next row, 6 apart") {
  const WrappedRows rows(200, {PageSize(100, 20), PageSize(94, 20), PageSize(60, 20)});
  CHECK(rows.frameOf(0) == PageRect(0, 0, 100, 20));
  CHECK(rows.frameOf(1) == PageRect(106, 0, 94, 20));
  CHECK(rows.frameOf(2) == PageRect(0, 26, 60, 20));
  CHECK(rows.height() == 46);
}

TEST_CASE("WrappedRows centers a low one in its row, as tall as the tallest one there") {
  const WrappedRows rows(200, {PageSize(24, 24), PageSize(80, 18)});
  CHECK(rows.frameOf(0) == PageRect(0, 0, 24, 24));
  CHECK(rows.frameOf(1) == PageRect(30, 3, 80, 18));
  CHECK(rows.height() == 24);
}

TEST_CASE("WrappedRows gives one wider than the row the whole row") {
  const WrappedRows rows(200, {PageSize(50, 20), PageSize(300, 20)});
  CHECK(rows.frameOf(1) == PageRect(0, 26, 200, 20));
}

TEST_CASE("WrappedRows with nothing to place have no height") {
  CHECK(WrappedRows(200, {}).height() == 0);
}
