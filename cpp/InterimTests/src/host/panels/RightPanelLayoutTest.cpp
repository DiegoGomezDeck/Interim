#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/RightPanelLayout.hpp"


static const PageRect AREA(0, 0, 176, 1000);

TEST_CASE("RightPanelLayout puts the button that closes the panel at the top left, and the Lobby and Save buttons side by side in the rest of its strip") {
  CHECK(RightPanelLayout(AREA).closeButtonFrame() == PageRect(8, 8, 44, 44));
  CHECK(RightPanelLayout(AREA).lobbyButtonFrame() == PageRect(60, 8, 50, 44));
  CHECK(RightPanelLayout(AREA).saveButtonFrame() == PageRect(118, 8, 50, 44));
}

TEST_CASE("RightPanelLayout puts the switch of the title bars under the Lobby button") {
  CHECK(RightPanelLayout(AREA).titleBarsFrame() == PageRect(8, 60, 160, 44));
}

TEST_CASE("RightPanelLayout puts the choices of the background and of the border side by side under the switch of the title bars") {
  CHECK(RightPanelLayout(AREA).backgroundFrame() == PageRect(8, 112, 76, 44));
  CHECK(RightPanelLayout(AREA).borderFrame() == PageRect(92, 112, 76, 44));
}

TEST_CASE("RightPanelLayout gives the info of the run the room under those choices down to the bottom of the area, within the margin of the Lobby button") {
  CHECK(RightPanelLayout(AREA).infoFrame() == PageRect(8, 164, 160, 828));
}

TEST_CASE("RightPanelLayout places all in an area anywhere on the page") {
  const RightPanelLayout layout(PageRect(20, 30, 176, 1000));
  CHECK(layout.closeButtonFrame() == PageRect(28, 38, 44, 44));
  CHECK(layout.lobbyButtonFrame() == PageRect(80, 38, 50, 44));
  CHECK(layout.saveButtonFrame() == PageRect(138, 38, 50, 44));
  CHECK(layout.titleBarsFrame() == PageRect(28, 90, 160, 44));
  CHECK(layout.backgroundFrame() == PageRect(28, 142, 76, 44));
  CHECK(layout.borderFrame() == PageRect(112, 142, 76, 44));
  CHECK(layout.infoFrame() == PageRect(28, 194, 160, 828));
}

TEST_CASE("RightPanelLayout with the button of the story of the demo puts it over the switch of the title bars, under the Overview button if there is one") {
  const RightPanelLayout ofARun = RightPanelLayout(AREA).withStoryButton();
  CHECK(ofARun.lobbyButtonFrame() == PageRect(60, 8, 50, 44));
  CHECK(ofARun.storyButtonFrame() == PageRect(8, 60, 160, 44));
  CHECK(ofARun.titleBarsFrame() == PageRect(8, 112, 160, 44));
  const RightPanelLayout ofARoom = RightPanelLayout::withOverviewButton(AREA).withStoryButton();
  CHECK(ofARoom.overviewButtonFrame() == PageRect(8, 60, 160, 44));
  CHECK(ofARoom.storyButtonFrame() == PageRect(8, 112, 160, 44));
  CHECK(ofARoom.titleBarsFrame() == PageRect(8, 164, 160, 44));
  CHECK(ofARoom.infoFrame() == PageRect(8, 268, 160, 724));
}

TEST_CASE("RightPanelLayout of a room's Alto puts the Overview button under the Lobby button, the switch of the title bars and the choices of the background and the border under it, and the info of the run under all") {
  const RightPanelLayout layout = RightPanelLayout::withOverviewButton(AREA);
  CHECK(layout.lobbyButtonFrame() == PageRect(60, 8, 50, 44));
  CHECK(layout.overviewButtonFrame() == PageRect(8, 60, 160, 44));
  CHECK(layout.titleBarsFrame() == PageRect(8, 112, 160, 44));
  CHECK(layout.backgroundFrame() == PageRect(8, 164, 76, 44));
  CHECK(layout.borderFrame() == PageRect(92, 164, 76, 44));
  CHECK(layout.infoFrame() == PageRect(8, 216, 160, 776));
}
