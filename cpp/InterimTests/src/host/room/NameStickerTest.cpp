#include "doctest.h"

#include "fakes/MachineFocusSpy.hpp"
#include "fakes/SameScreens.hpp"
#include "host/panels/GeometryPrinting.hpp"
#include "host/room/ArrangementPages.hpp"
#include "host/room/LargeAlto.hpp"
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
  CHECK(sticker.label() == PageRect(156, 404, 198, 27));
  CHECK(sticker.textSize() == 15);
  CHECK(sticker.place() == PageRect(100, 375, 310, 60));
}

TEST_CASE("NameSticker of a small monitor keeps a height and a letter that can be read, and a place for a finger") {
  const PageRect    monitor(100, 50, 124, 154);
  const NameSticker sticker(monitor);
  CHECK(sticker.label() == PageRect(104, 187.4, 116, 15));
  CHECK(sticker.textSize() == 10.5);
  CHECK(sticker.place() == PageRect(100, 180, 124, FINGER));
  CHECK_FALSE(sticker.hasArrows());
}

TEST_CASE("NameSticker has its arrows at both sides of the name, each with a place for a finger") {
  const NameSticker sticker(PageRect(100, 50, 310, 385));
  CHECK(sticker.hasArrows());
  CHECK(sticker.reduceIcon() == PageRect(128, 405.5, 24, 24));
  CHECK(sticker.enlargeIcon() == PageRect(358, 405.5, 24, 24));
  CHECK(sticker.reducePlace() == PageRect(118, 375, 44, 60));
  CHECK(sticker.enlargePlace() == PageRect(348, 375, 44, 60));
}

TEST_CASE("NameSticker keeps its arrows on the monitor, and its name between them, down to the smallest one that has them") {
  for (const double width : { 150.0, 190.0, 400.0, 700.0 }) {
    const PageRect    monitor(0, 0, width, width * 385 / 310);
    const NameSticker sticker(monitor);
    CHECK(sticker.hasArrows());
    CHECK(sticker.reducePlace().minX() >= 0);
    CHECK(sticker.enlargePlace().maxX() <= width);
    CHECK(sticker.reduceIcon().maxX() < sticker.label().minX());
    CHECK(sticker.enlargeIcon().minX() > sticker.label().maxX());
    CHECK(sticker.label().width() >= 75);
  }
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
  LargeAlto::show(1, &stage);
  CHECK(stage.hasNamesOnTheMonitors());
  stage.toggleAlone(1);
  const ScreenPlacement alone = stage.placement();
  CHECK_FALSE(stage.hasNamesOnTheMonitors());
  CHECK(std::min(alone.titleOf(1).width(), alone.titleOf(1).height()) == 38);
}
