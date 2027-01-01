#include "doctest.h"

#include "room/PrintedSheets.hpp"
#include "room/TypingPlace.hpp"

#include <vector>


static const PageRect DOVER  = PageRect(100, 200, 1987, 1054);
static const PageRect ICON   = PageRect(300, 400, 36, 36);
static const PageRect HYTYPE = PageRect(1000, 500, 597, 302);

static bool isInside(const PageRect& inner, const PageRect& outer) {
  return inner.minX() >= outer.minX() && inner.maxX() <= outer.maxX() && inner.minY() >= outer.minY() && inner.maxY() <= outer.maxY();
}

TEST_CASE("PrintedSheets lie in the box at the left end of the Dover, the last one lowest and in front, each a little lower than the one before") {
  const PrintedSheets sheets = PrintedSheets::ofADover(0, DOVER);
  CHECK(sheets.hasBox());
  CHECK(sheets.box().maxX() < DOVER.minX() + DOVER.width() / 8);
  CHECK(sheets.piled(0).empty());
  const std::vector<PageRect> three = sheets.piled(3);
  CHECK(three.size() == 3);
  CHECK(three[0].minY() < three[1].minY());
  CHECK(three[1].minY() < three[2].minY());
  CHECK(three[2] == sheets.piled(1)[0]);
  CHECK(isInside(three[2], sheets.box()));
}

TEST_CASE("PrintedSheets shows only the last sheets of a long pile, all in the box") {
  const PrintedSheets         sheets = PrintedSheets::ofADover(0, DOVER);
  const std::vector<PageRect> pile = sheets.piled(100);
  CHECK(pile.size() == (size_t) PrintedSheets::MOST_PILED);
  CHECK(isInside(pile.front(), sheets.box()));
}

TEST_CASE("PrintedSheets has its mark, a small upright paper, on the box of the Dover, and on the left corner of an icon, where there is no box") {
  const PrintedSheets drawn = PrintedSheets::ofADover(0, DOVER);
  CHECK(drawn.mark().height() > drawn.mark().width());
  CHECK(drawn.mark().midX() == doctest::Approx(drawn.box().midX()));
  CHECK(drawn.mark().maxY() <= drawn.box().minY());
  const PrintedSheets iconic = PrintedSheets::ofAnIcon(1, ICON);
  CHECK(iconic.machine() == 1);
  CHECK_FALSE(iconic.hasBox());
  CHECK(iconic.piled(3).empty());
  CHECK(iconic.mark().contains(PagePoint(ICON.minX(), ICON.minY())));
}

TEST_CASE("PrintedSheets keeps its mark readable and its button large enough for a finger, however small the Dover") {
  const PageRect      small = PageRect(100, 200, 198.7, 105.4);
  const PrintedSheets sheets = PrintedSheets::ofADover(0, small);
  CHECK(sheets.mark().width() > 17);
  CHECK(sheets.button().width() >= 44);
  CHECK(sheets.button().height() >= 44);
  CHECK(sheets.button().contains(PagePoint(sheets.mark().midX(), sheets.mark().midY())));
  CHECK(sheets.button().contains(PagePoint(sheets.box().midX(), sheets.box().midY())));
}

TEST_CASE("PrintedSheets has its mark standing on the HyType, at the left of its paper and clear of its carriage, and no box, as the HyType has none") {
  const PrintedSheets sheets = PrintedSheets::ofAHyType(2, HYTYPE);
  const TypingPlace   typing(2, HYTYPE, 0);
  CHECK(sheets.machine() == 2);
  CHECK_FALSE(sheets.hasBox());
  CHECK(sheets.piled(3).empty());
  CHECK(sheets.mark().minX() > HYTYPE.minX());
  CHECK(sheets.mark().minY() < HYTYPE.minY());
  CHECK(sheets.mark().maxY() == doctest::Approx(typing.opening().maxY()).epsilon(0.01));
  CHECK(sheets.mark().height() > sheets.mark().width());
  CHECK(sheets.mark().maxX() < typing.sheet().minX());
  CHECK(sheets.mark().maxY() < typing.slot().minY());
  CHECK(isInside(HYTYPE, sheets.button()));
}

TEST_CASE("PrintedSheets keeps the mark of a small HyType readable, and off its paper") {
  const PageRect      small  = PageRect(1000, 500, 59.7, 30.2);
  const PrintedSheets sheets = PrintedSheets::ofAHyType(0, small);
  CHECK(sheets.mark().width() > 17);
  CHECK(sheets.mark().maxY() < TypingPlace(0, small, 0).slot().minY());
  CHECK(sheets.mark().maxX() <= TypingPlace(0, small, 0).sheet().minX());
  CHECK(sheets.button().contains(PagePoint(sheets.mark().midX(), sheets.mark().midY())));
}
