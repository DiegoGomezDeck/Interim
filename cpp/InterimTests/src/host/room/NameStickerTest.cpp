#include "doctest.h"

#include "fakes/MachineFocusSpy.hpp"
#include "fakes/SameScreens.hpp"
#include "host/panels/GeometryPrinting.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/AltoDrawing.hpp"
#include "room/NameSticker.hpp"
#include "room/OverviewArrangement.hpp"
#include "room/RoomStage.hpp"

#include <algorithm>
#include <vector>


static const std::vector<AltoPage>     PAGES  = { IPAD_LANDSCAPE, IPAD_PORTRAIT, IPAD_MINI_PORTRAIT, IPHONE_LANDSCAPE, IPHONE_PORTRAIT, WEB_RETINA };
static const std::vector<AltoPortrait> DRAWN  = { AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE };
static const double                    FINGER = 44;
static const double                    ROUNDS = 0.51;

static void open(const AltoPage& page, AltoPortrait portrait, RoomStage* stage) {
  stage->resize(page.rect(), page.rect(), 2);
  stage->drawAltosAs(portrait);
}

TEST_CASE("NameSticker is on the lower edge of the monitor, centred, and is pressed anywhere from the screen down") {
  const PageRect    monitor(100, 50, 310, 385);
  const NameSticker sticker(monitor);
  CHECK(sticker.label() == PageRect(110, 404, 290, 27));
  CHECK(sticker.textSize() == 15);
  CHECK(sticker.place() == PageRect(100, 375, 310, 60));
}

TEST_CASE("NameSticker of a small monitor keeps a height and a letter that can be read, and a place for a finger") {
  const PageRect    monitor(100, 50, 155, 192.5);
  const NameSticker sticker(monitor);
  CHECK(sticker.label() == PageRect(105, 225.5, 145, 15));
  CHECK(sticker.textSize() == 10.5);
  CHECK(sticker.place() == PageRect(100, 212.5, 155, FINGER));
}

TEST_CASE("NameSticker of a tiny monitor is whole inside the place where it is pressed") {
  const NameSticker sticker(PageRect(0, 0, 62, 77));
  CHECK(sticker.label().minY() == sticker.place().minY());
}

TEST_CASE("RoomStage puts the name of each drawn Alto on its monitor, under its screen and inside the page, whether the title bars show or not") {
  for (const AltoPage& page : PAGES) {
    for (const int machines : { 1, 2, 3, 4 }) {
      for (const AltoPortrait portrait : DRAWN) {
        MachineFocusSpy focus;
        RoomStage       stage(&focus, machines, ALTO);
        open(page, portrait, &stage);
        const ScreenPlacement placement = stage.placement();
        CHECK(stage.hasNamesOnTheMonitors());
        for (int machine = 0; machine < machines; machine++) {
          const PageRect    monitor = placement.framesOf(machine).monitor();
          const NameSticker sticker(monitor);
          CHECK(placement.titleOf(machine) == sticker.place());
          CHECK_FALSE(placement.hasTurnedTitle(machine));
          CHECK(sticker.place().height() >= FINGER);
          CHECK(sticker.place().minY() + ROUNDS >= std::min(placement.frameOf(machine).maxY(), sticker.label().minY()));
          CHECK(sticker.place().maxY() <= page.rect().maxY());
        }
        stage.showTitleBars(false);
        CHECK(stage.placement() == placement);
      }
    }
  }
}

TEST_CASE("RoomStage gives the drawn Altos the space of the title bars that they do not have") {
  int larger = 0;
  for (const AltoPage& page : PAGES) {
    for (const int machines : { 2, 3, 4 }) {
      for (const AltoPortrait portrait : DRAWN) {
        MachineFocusSpy focus;
        RoomStage       stage(&focus, machines, ALTO);
        open(page, portrait, &stage);
        const double titled = OverviewArrangement(page.withAlto(AltoDrawing::of(portrait, ALTO, false).size()), machines).placement().zoom();
        CHECK(stage.placement().zoom() >= titled - 1e-9);
        larger += stage.placement().zoom() > titled * 1.01 ? 1 : 0;
      }
    }
  }
  CHECK(larger > 0);
}

TEST_CASE("RoomStage keeps the title bar over an Alto shown as its screen or alone, and names a drawn one on its monitor with the focus too") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  open(IPAD_LANDSCAPE, AltoPortrait::SCREEN, &stage);
  CHECK_FALSE(stage.hasNamesOnTheMonitors());
  stage.drawAltosAs(AltoPortrait::WHOLE);
  stage.focus(1);
  CHECK(stage.hasNamesOnTheMonitors());
  stage.toggleAlone(1);
  const ScreenPlacement alone = stage.placement();
  CHECK_FALSE(stage.hasNamesOnTheMonitors());
  CHECK(std::min(alone.titleOf(1).width(), alone.titleOf(1).height()) == 38);
}
