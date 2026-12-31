#include "doctest.h"

#include "fakes/MachineFocusSpy.hpp"
#include "fakes/SameScreens.hpp"
#include "host/panels/GeometryPrinting.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/AloneArrangement.hpp"
#include "room/FocusArrangement.hpp"
#include "room/OverviewArrangement.hpp"
#include "room/PanelButton.hpp"
#include "room/RoomStage.hpp"
#include "screen/AntialiasedScaling.hpp"
#include "screen/PixelPerfectScaling.hpp"

#include <vector>


static const AntialiasedScaling  FILL;
static const PixelPerfectScaling WHOLE_PIXELS;

static PagePoint middleOf(const PageRect& frame) {
  return PagePoint(frame.midX(), frame.midY());
}

static void putOn(const AltoPage& page, double pixelsPerPoint, RoomStage* stage) {
  stage->resize(page.rect(), page.rect(), pixelsPerPoint);
}

TEST_CASE("RoomStage starts a room of two or more in the overview, its first Alto focused, and a room of one with its Alto filling the page") {
  MachineFocusSpy focus;
  RoomStage       two(&focus, 2, ALTO);
  putOn(IPAD_PORTRAIT, 2, &two);
  CHECK(two.stop() == RoomStop::OVERVIEW);
  CHECK(two.focused() == 0);
  CHECK(two.placement() == OverviewArrangement(IPAD_PORTRAIT, 2).placement());

  RoomStage one(&focus, 1, ALTO);
  putOn(IPAD_PORTRAIT, 2, &one);
  CHECK(one.stop() == RoomStop::FILL);
  CHECK(one.focused() == 0);
  CHECK(one.placement() == FocusArrangement(IPAD_PORTRAIT, 1, 0, FILL).placement());
  CHECK(focus.focuses().empty());
}

TEST_CASE("RoomStage moves the focus to a thumbnail tapped, which takes the place of the large one; a tap on the focused one or in a gap does nothing") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 3, ALTO);
  putOn(IPAD_PORTRAIT, 2, &stage);
  stage.enlarge(0);
  CHECK(stage.tap(middleOf(stage.placement().frameOf(1))));
  CHECK(stage.focused() == 1);
  CHECK(stage.stop() == RoomStop::FILL);
  CHECK(stage.placement() == FocusArrangement(IPAD_PORTRAIT, 3, 1, FILL).placement());
  CHECK_FALSE(stage.tap(middleOf(stage.placement().frameOf(1))));
  CHECK_FALSE(stage.tap(PagePoint(1, 1)));
  CHECK(stage.tap(middleOf(stage.placement().frameOf(2))));
  CHECK(stage.focused() == 2);
  CHECK(focus.focuses() == std::vector<int>({ 1, 2 }));
}

TEST_CASE("RoomStage goes one stop with each spread: the Alto under the fingers at whole pixels, filling the free space, alone; and back with each pinch, to the overview") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 3, ALTO);
  putOn(IPAD_PORTRAIT, 2, &stage);
  const PagePoint fingers = middleOf(stage.placement().frameOf(2));
  CHECK(stage.spread(fingers));
  CHECK(stage.focused() == 2);
  CHECK(stage.stop() == RoomStop::WHOLE_PIXELS);
  CHECK(stage.placement() == FocusArrangement(IPAD_PORTRAIT, 3, 2, WHOLE_PIXELS).placement());
  CHECK(stage.spread(fingers));
  CHECK(stage.stop() == RoomStop::FILL);
  CHECK(stage.spread(fingers));
  CHECK(stage.stop() == RoomStop::ALONE);
  CHECK(stage.placement() == AloneArrangement(IPAD_PORTRAIT, 2).placement());
  CHECK_FALSE(stage.spread(fingers));
  CHECK(stage.pinch());
  CHECK(stage.stop() == RoomStop::FILL);
  CHECK(stage.pinch());
  CHECK(stage.stop() == RoomStop::WHOLE_PIXELS);
  CHECK(stage.pinch());
  CHECK(stage.stop() == RoomStop::OVERVIEW);
  CHECK_FALSE(stage.pinch());
  CHECK(stage.focused() == 2);
  CHECK(focus.focuses() == std::vector<int>({ 2 }));
}

TEST_CASE("RoomStage skips the stop that shows the same as the one it leaves, whole pixels and filling on an iPad in landscape") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 3, ALTO);
  putOn(IPAD_LANDSCAPE, 2, &stage);
  const PagePoint fingers = middleOf(stage.placement().frameOf(0));
  CHECK(stage.spread(fingers));
  CHECK(stage.spread(fingers));
  CHECK(stage.stop() == RoomStop::ALONE);
  CHECK(stage.pinch());
  CHECK(stage.stop() == RoomStop::FILL);
  CHECK(stage.pinch());
  CHECK(stage.stop() == RoomStop::OVERVIEW);
}

TEST_CASE("RoomStage does nothing when the fingers spread on no Alto of the overview") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  putOn(IPAD_PORTRAIT, 2, &stage);
  CHECK_FALSE(stage.spread(PagePoint(1, 1)));
  CHECK(stage.stop() == RoomStop::OVERVIEW);
}

TEST_CASE("RoomStage has no overview for a room of one: a pinch at whole pixels leaves it there") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  putOn(IPAD_PORTRAIT, 2, &stage);
  CHECK(stage.pinch());
  CHECK(stage.stop() == RoomStop::WHOLE_PIXELS);
  CHECK_FALSE(stage.pinch());
  stage.showOverview();
  CHECK(stage.stop() == RoomStop::WHOLE_PIXELS);
  CHECK(stage.focused() == 0);
}

TEST_CASE("RoomStage keeps whole pixels when the focus moves to another Alto, which takes the place of the large one") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 3, ALTO);
  putOn(IPAD_PORTRAIT, 2, &stage);
  stage.spread(middleOf(stage.placement().frameOf(0)));
  CHECK(stage.focus(1));
  CHECK(stage.stop() == RoomStop::WHOLE_PIXELS);
  CHECK(stage.isTheLargest(1));
}

TEST_CASE("RoomStage gives the focus to the Alto tapped in the overview, where it is, none of them larger") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 3, ALTO);
  putOn(IPAD_LANDSCAPE, 2, &stage);
  const ScreenPlacement overview = stage.placement();
  CHECK(stage.tap(middleOf(overview.frameOf(2))));
  CHECK(stage.focused() == 2);
  CHECK(stage.stop() == RoomStop::OVERVIEW);
  CHECK(stage.placement() == overview);
  CHECK_FALSE(stage.tap(middleOf(overview.frameOf(2))));
  CHECK(focus.focuses() == std::vector<int>({ 2 }));
}

TEST_CASE("RoomStage enlarges an Alto one step at a time, with the focus: the largest, then alone; and reduces it back to the overview, where it keeps the focus") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 3, ALTO);
  putOn(IPAD_PORTRAIT, 2, &stage);
  CHECK_FALSE(stage.canReduce(0));
  stage.enlarge(1);
  CHECK(stage.stop() == RoomStop::FILL);
  CHECK(stage.isTheLargest(1));
  CHECK(stage.canReduce(1));
  CHECK_FALSE(stage.canReduce(0));
  CHECK(stage.canEnlarge());
  stage.enlarge(1);
  CHECK(stage.stop() == RoomStop::ALONE);
  CHECK_FALSE(stage.canEnlarge());
  stage.enlarge(1);
  CHECK(stage.stop() == RoomStop::ALONE);
  CHECK(stage.canReduce(1));
  stage.reduce();
  CHECK(stage.stop() == RoomStop::FILL);
  stage.reduce();
  CHECK(stage.stop() == RoomStop::OVERVIEW);
  CHECK(stage.focused() == 1);
  CHECK(focus.focuses() == std::vector<int>({ 1 }));
}

TEST_CASE("RoomStage takes an Alto alone at once where the large one would be no larger than in the overview, two Altos on an iPhone in landscape, and reduces it back there") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  putOn(IPHONE_LANDSCAPE, 3, &stage);
  stage.enlarge(1);
  CHECK(stage.stop() == RoomStop::ALONE);
  CHECK(stage.focused() == 1);
  stage.reduce();
  CHECK(stage.stop() == RoomStop::OVERVIEW);
}

TEST_CASE("RoomStage enlarges another Alto in the place of the largest, and none that the room does not have") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 3, ALTO);
  putOn(IPAD_PORTRAIT, 2, &stage);
  stage.enlarge(1);
  stage.enlarge(2);
  CHECK(stage.stop() == RoomStop::FILL);
  CHECK(stage.isTheLargest(2));
  stage.enlarge(3);
  CHECK(stage.isTheLargest(2));
}

TEST_CASE("RoomStage enlarges the Alto of a room of one to the whole window, and reduces it to its room, where it cannot be reduced") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  putOn(IPAD_PORTRAIT, 2, &stage);
  CHECK_FALSE(stage.canReduce(0));
  stage.enlarge(0);
  CHECK(stage.stop() == RoomStop::ALONE);
  CHECK(stage.canReduce(0));
  stage.reduce();
  CHECK(stage.stop() == RoomStop::FILL);
}

TEST_CASE("RoomStage has nothing to do to focus the Alto already focused, nor one the room does not have") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  putOn(IPAD_PORTRAIT, 2, &stage);
  CHECK_FALSE(stage.focus(0));
  CHECK_FALSE(stage.focus(-1));
  CHECK_FALSE(stage.focus(2));
  CHECK(focus.focuses().empty());
}

TEST_CASE("RoomStage takes an Alto alone at once, from any stop, and comes back to the stop it left") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 3, ALTO);
  putOn(IPAD_PORTRAIT, 2, &stage);
  stage.toggleAlone(1);
  CHECK(stage.stop() == RoomStop::ALONE);
  CHECK(stage.focused() == 1);
  stage.toggleAlone(1);
  CHECK(stage.stop() == RoomStop::OVERVIEW);
  CHECK(stage.focused() == 1);
  stage.spread(middleOf(stage.placement().frameOf(0)));
  stage.toggleAlone(2);
  CHECK(stage.focused() == 2);
  stage.toggleAlone(2);
  CHECK(stage.stop() == RoomStop::WHOLE_PIXELS);
  CHECK(stage.focused() == 2);
}

TEST_CASE("RoomStage gives the Alto alone the whole window, over what the host has around the room's page") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  const PageRect  window(0, 0, 1440, 900);
  stage.resize(WEB_RETINA.rect(), window, 2);
  stage.toggleAlone(0);
  CHECK(stage.placement() == AloneArrangement(AltoPage(window, ALTO, 2), 0).placement());
}

TEST_CASE("RoomStage opens an Alto's card at the corner of its screen, and moves it into the page when it would leave it") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 3, ALTO);
  putOn(IPAD_LANDSCAPE, 2, &stage);
  const PageRect first = stage.placement().frameOf(0);
  const PageRect last  = stage.placement().frameOf(2);
  CHECK(stage.cardOf(0, PageSize(330, 300)) == PageRect(first.minX() + 4, first.minY() + 4, 330, 300));
  CHECK(stage.cardOf(2, PageSize(600, 300)) == PageRect(1194 - 600 - 4, last.minY() + 4, 600, 300));
  CHECK(stage.cardOf(0, PageSize(330, 820)) == PageRect(first.minX() + 4, 834 - 820 - 4, 330, 820));
}

TEST_CASE("RoomStage turns apart as a spread, together as a pinch, and does nothing for no turn") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 3, ALTO);
  putOn(IPAD_PORTRAIT, 2, &stage);
  const PagePoint fingers = middleOf(stage.placement().frameOf(2));
  CHECK_FALSE(stage.turn(PinchTurn::NONE, fingers));
  CHECK(stage.turn(PinchTurn::APART, fingers));
  CHECK(stage.stop() == RoomStop::WHOLE_PIXELS);
  CHECK(stage.turn(PinchTurn::TOGETHER, fingers));
  CHECK(stage.stop() == RoomStop::OVERVIEW);
}

TEST_CASE("RoomStage shows the focused one of four Altos at two pixels for each Alto point, its title turned, on the whole height of an 11-inch iPad in landscape") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 4, ALTO);
  putOn(IPAD_LANDSCAPE, 2, &stage);
  CHECK(stage.spread(middleOf(stage.placement().frameOf(0))));
  CHECK(stage.placement().zoom() == 1);
  CHECK(stage.placement().hasTurnedTitle(0));
}

TEST_CASE("RoomStage goes from the overview straight to filling the free space when whole pixels show the focused Alto hardly larger than the overview does") {
  const AltoPage  aboveTheHomeIndicator(PageRect(0, 0, 1194, 814), ALTO, 2);
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 4, ALTO);
  putOn(aboveTheHomeIndicator, 2, &stage);
  const PagePoint fingers = middleOf(stage.placement().frameOf(0));
  CHECK(stage.spread(fingers));
  CHECK(stage.placement() == FocusArrangement(aboveTheHomeIndicator, 4, 0, FILL).placement());
  CHECK(stage.spread(fingers));
  CHECK(stage.stop() == RoomStop::ALONE);
  CHECK(stage.pinch());
  CHECK(stage.pinch());
  CHECK(stage.stop() == RoomStop::OVERVIEW);
}

TEST_CASE("RoomStage keeps whole pixels for a room of one, however small") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  putOn(IPHONE_LANDSCAPE, 3, &stage);
  CHECK(stage.pinch());
  CHECK(stage.placement() == FocusArrangement(IPHONE_LANDSCAPE, 1, 0, WHOLE_PIXELS).placement());
}

TEST_CASE("RoomStage counts the title bars of the Altos in its placement while they show, and keeps that when the page changes") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 4, ALTO);
  putOn(IPAD_PORTRAIT, 2, &stage);
  stage.showTitleBars(false);
  const AltoPage withoutBars = IPAD_PORTRAIT.withTitleBars(TitleBars::hidden());
  CHECK(stage.placement() == OverviewArrangement(withoutBars, 4).placement());
  putOn(IPAD_LANDSCAPE, 2, &stage);
  CHECK(stage.placement() == OverviewArrangement(IPAD_LANDSCAPE.withTitleBars(TitleBars::hidden()), 4).placement());
  stage.toggleAlone(1);
  CHECK(stage.placement() == AloneArrangement(IPAD_LANDSCAPE.withTitleBars(TitleBars::hidden()), 1).placement());
  stage.toggleAlone(1);
  stage.showTitleBars(true);
  CHECK(stage.placement() == OverviewArrangement(IPAD_LANDSCAPE, 4).placement());
}

TEST_CASE("RoomStage leaves the Altos where they are while its panel button reaches none") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  putOn(IPAD_LANDSCAPE, 2, &stage);
  stage.showPanelButton(true);
  CHECK(stage.placement() == FocusArrangement(IPAD_LANDSCAPE, 1, 0, FILL).placement());
  CHECK(stage.panelButton() == PanelButton(IPAD_LANDSCAPE.rect()).frame());
}

TEST_CASE("RoomStage makes room for its panel button above it or at its left, where the Altos are larger, and gives the Altos the whole page back without it") {
  MachineFocusSpy focus;
  RoomStage       upright(&focus, 1, ALTO);
  putOn(IPAD_PORTRAIT, 2, &upright);
  upright.showPanelButton(true);
  const PanelButton button(IPAD_PORTRAIT.rect());
  CHECK(upright.placement() == FocusArrangement(IPAD_PORTRAIT.withRect(button.pageAbove()), 1, 0, FILL).placement());
  CHECK_FALSE(upright.placement().reaches(button.frame()));
  upright.showPanelButton(false);
  CHECK(upright.placement() == FocusArrangement(IPAD_PORTRAIT, 1, 0, FILL).placement());

  const AltoPage overTheKeyboard(PageRect(0, 0, 440, 600), ALTO, 3);
  RoomStage      low(&focus, 1, ALTO);
  putOn(overTheKeyboard, 3, &low);
  low.showPanelButton(true);
  CHECK(low.placement() == FocusArrangement(overTheKeyboard.withRect(PanelButton(overTheKeyboard.rect()).pageBeside()), 1, 0, FILL).placement());
}

TEST_CASE("RoomStage puts its panel button in the whole window while an Alto is alone, and makes room for it there too") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  const PageRect  window(0, 0, 834, 1194);
  stage.resize(PageRect(0, 0, 834, 1000), window, 2);
  stage.showPanelButton(true);
  stage.toggleAlone(1);
  CHECK(stage.panelButton() == PanelButton(window).frame());
  CHECK(stage.placement() == AloneArrangement(IPAD_PORTRAIT.withRect(PanelButton(window).pageAbove()), 1).placement());
}
