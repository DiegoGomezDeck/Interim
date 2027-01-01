#include "doctest.h"

#include "panels/EdgePanels.hpp"
#include "panels/PanelThicknesses.hpp"
#include "screen/AntialiasedScaling.hpp"


static const PageSize IPAD_11(834, 1194);
static const PageSize IPAD_MINI(744, 1133);
static const PageSize IPAD_9TH(768, 1024);
static const PageSize IPAD_13(1024, 1366);
static const PageSize IPAD_11_WIDE(1194, 834);
static const PageSize IPHONE_SE(375, 667);
static const PageSize IPHONE_15(393, 759);

static void checkIPadThicknesses(const PageSize& page, double halfOfTheShortSide) {
  const PanelThicknesses thicknesses(page);
  CHECK(thicknesses.keyboardPanel() == doctest::Approx(270));
  CHECK(thicknesses.keysetPanel() == doctest::Approx(290));
  CHECK(thicknesses.rightPanel() == doctest::Approx(halfOfTheShortSide));
}

TEST_CASE("PanelThicknesses gives an 11-inch iPad in portrait 270 points for the keyboard, 290 for the keyset and half of its width, 417, for the right panel") {
  checkIPadThicknesses(IPAD_11, 417);
}

TEST_CASE("PanelThicknesses gives every iPad the same keyboard and keyset, from the iPad mini, the narrowest, to the 13-inch iPad, and a right panel of half its short side, in landscape too") {
  checkIPadThicknesses(IPAD_MINI, 372);
  checkIPadThicknesses(IPAD_9TH, 384);
  checkIPadThicknesses(IPAD_13, 512);
  checkIPadThicknesses(IPAD_11_WIDE, 417);
}

TEST_CASE("PanelThicknesses narrows the panels with the page on a page narrower than an iPad mini, as an iPhone SE's") {
  const PanelThicknesses thicknesses(IPHONE_SE);
  CHECK(thicknesses.keyboardPanel() == doctest::Approx(225));
  CHECK(thicknesses.keysetPanel() == doctest::Approx(94));
  CHECK(thicknesses.rightPanel() == doctest::Approx(337.5));
}

TEST_CASE("PanelThicknesses narrows the panels of an iPhone 15 by its width") {
  const PanelThicknesses thicknesses(IPHONE_15);
  CHECK(thicknesses.keyboardPanel() == doctest::Approx(235.8));
  CHECK(thicknesses.keysetPanel() == doctest::Approx(94));
  CHECK(thicknesses.rightPanel() == doctest::Approx(353.7));
}

TEST_CASE("PanelThicknesses gives an iPhone in landscape the right panel it has in portrait, nine tenths of its short side") {
  CHECK(PanelThicknesses(PageSize(844, 390)).rightPanel() == doctest::Approx(351));
}

TEST_CASE("PanelThicknesses lays the keyset along the bottom of a page both narrow and upright, 94 points high, and at the left of any other") {
  CHECK(PanelThicknesses(IPHONE_15).keysetSide() == Edge::BOTTOM);
  CHECK(PanelThicknesses(PageSize(499, 1000)).keysetSide() == Edge::BOTTOM);
  CHECK(PanelThicknesses(PageSize(500, 1000)).keysetSide() == Edge::LEFT);
  CHECK(PanelThicknesses(IPAD_11).keysetSide() == Edge::LEFT);
  CHECK(PanelThicknesses(PageSize(480, 400)).keysetSide() == Edge::LEFT);
  CHECK(PanelThicknesses(PageSize(480, 400)).keysetPanel() == doctest::Approx(216));
}

TEST_CASE("PanelThicknesses gives the keyboard at most 200 points on a low page, as an iPhone's in landscape or a low window of the iPad") {
  CHECK(PanelThicknesses(PageSize(844, 390)).keyboardPanel() == doctest::Approx(200));
  CHECK(PanelThicknesses(PageSize(800, 499)).keyboardPanel() == doctest::Approx(200));
  CHECK(PanelThicknesses(PageSize(300, 400)).keyboardPanel() == doctest::Approx(180));
  CHECK(PanelThicknesses(PageSize(800, 500)).keyboardPanel() == doctest::Approx(270));
}

TEST_CASE("PanelThicknesses says that the right panel covers the room on an iPhone in portrait, and that a card fits beside it on an iPad and on an iPhone in landscape") {
  CHECK(PanelThicknesses(IPHONE_15).rightPanelCoversTheRoom());
  CHECK_FALSE(PanelThicknesses(IPAD_11).rightPanelCoversTheRoom());
  CHECK_FALSE(PanelThicknesses(IPAD_11_WIDE).rightPanelCoversTheRoom());
  CHECK_FALSE(PanelThicknesses(PageSize(844, 390)).rightPanelCoversTheRoom());
}

TEST_CASE("PanelThicknesses leaves the antialiased screen of an iPhone SE most of the page's width with the keyboard open, at one pixel for each Alto point, as the fill is less than a tenth above it") {
  const PanelThicknesses   thicknesses(IPHONE_SE);
  const PageRect           page(0, 0, IPHONE_SE.width(), IPHONE_SE.height());
  const AntialiasedScaling scaling;
  EdgePanels               panels;
  panels.add(Edge::BOTTOM, thicknesses.keyboardPanel());
  panels.open(Edge::BOTTOM);
  const PageRect screen = scaling.screenIn(page, panels.freeIn(page), PageSize(606, 808), 2);
  CHECK(screen.width() == doctest::Approx(303));
  CHECK(screen.height() == doctest::Approx(404));
}

TEST_CASE("PanelThicknesses gives Setup the right panel, and the whole page, but its left margin and the grip, to enter an upright iPhone") {
  CHECK(PanelThicknesses(IPAD_11).setupPanel(true) == 417);
  CHECK(PanelThicknesses(PageSize(844, 390)).setupPanel(true) == doctest::Approx(351));
  CHECK(PanelThicknesses(IPHONE_15).setupPanel(true) == 393 + 10);
  CHECK(PanelThicknesses(IPHONE_15).setupPanel(false) == doctest::Approx(353.7));
}
