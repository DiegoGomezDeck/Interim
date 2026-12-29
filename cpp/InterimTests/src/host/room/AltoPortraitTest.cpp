#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "fakes/SameScreens.hpp"
#include "host/panels/GeometryPrinting.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/RoomStage.hpp"

#include <vector>


static const std::vector<AltoPage>     PAGES  = { IPAD_LANDSCAPE, IPAD_PORTRAIT, IPAD_MINI_PORTRAIT, IPHONE_LANDSCAPE, IPHONE_PORTRAIT, WEB_RETINA };
static const std::vector<AltoPortrait> DRAWN  = { AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE };
static const std::vector<int>          ALTOS  = { 1, 2, 3, 4 };
static const double                    ROUNDS = 0.51;

static RoomWiring wiringOf(int machines) {
  std::string list;
  for (int machine = 0; machine < machines; machine++) {
    list += std::string(machine == 0 ? "" : ", ") + "{\"label\": \"Alto\", \"drive0\": null, \"hostAddress\": \"" + std::to_string(machine + 1) + "\", \"printer\": \"dover\", \"trident0\": \"blank T-300\"}";
  }
  return RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [" + list + "]}"));
}

static void open(const AltoPage& page, int machines, AltoPortrait portrait, RoomStage* stage) {
  stage->resize(page.rect(), page.rect(), 2);
  stage->showPanelButton(true);
  stage->wire(wiringOf(machines));
  stage->drawAltosAs(portrait);
}

static bool isInside(const PageRect& rect, const PageRect& page) {
  return rect.minX() >= page.minX() - ROUNDS && rect.minY() >= page.minY() - ROUNDS && rect.maxX() <= page.maxX() + ROUNDS && rect.maxY() <= page.maxY() + ROUNDS;
}

TEST_CASE("RoomStage shows only the screen of each Alto until another portrait is chosen") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  stage.resize(IPAD_LANDSCAPE.rect(), IPAD_LANDSCAPE.rect(), 2);
  CHECK(stage.drawing().empty());
  CHECK(stage.placement().framesOf(0).body() == stage.placement().frameOf(0));
}

TEST_CASE("RoomStage draws each Alto of the whole room around its screen, which keeps its shape, inside the page and apart from each other and from the button that opens the panel") {
  for (const AltoPage& page : PAGES) {
    for (const int machines : ALTOS) {
      for (const AltoPortrait portrait : DRAWN) {
        for (const bool isWired : { false, true }) {
          MachineFocusSpy focus;
          RoomStage       stage(&focus, machines, ALTO);
          open(page, machines, portrait, &stage);
          stage.showWiring(isWired);
          const ScreenPlacement placement = stage.placement();
          CHECK_FALSE(stage.drawing().empty());
          for (const DrawnBox& box : stage.drawing()) {
            CHECK(isInside(box.rect(), page.rect()));
          }
          for (int machine = 0; machine < machines; machine++) {
            const AltoFrames& alto = placement.framesOf(machine);
            CHECK(isInside(alto.screen(), alto.monitor()));
            CHECK(isInside(alto.monitor(), alto.body()));
            CHECK(alto.screen().height() / alto.screen().width() == doctest::Approx(ALTO.height() / ALTO.width()));
            CHECK_FALSE(alto.body().meets(stage.panelButton()));
            for (int other = 0; other < machine; other++) {
              CHECK_FALSE(alto.body().meets(placement.framesOf(other).body()));
            }
          }
          for (const PlacedDevice& device : stage.schematic().devices()) {
            CHECK(isInside(device.frame(), page.rect()));
            CHECK_FALSE(device.icon().meets(stage.panelButton()));
            for (int machine = 0; machine < machines; machine++) {
              CHECK_FALSE(device.icon().meets(placement.framesOf(machine).body()));
            }
          }
          for (const PageRect& drop : stage.schematic().drops()) {
            CHECK(isInside(drop, page.rect()));
          }
        }
      }
    }
  }
}

TEST_CASE("RoomStage draws the whole Alto smaller than the one with its keyboard, and that one smaller than its screen alone") {
  MachineFocusSpy     focus;
  std::vector<double> zooms;
  for (const AltoPortrait portrait : { AltoPortrait::SCREEN, AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    RoomStage stage(&focus, 2, ALTO);
    open(IPAD_LANDSCAPE, 2, portrait, &stage);
    zooms.push_back(stage.placement().zoom());
  }
  CHECK(zooms[0] > zooms[1]);
  CHECK(zooms[1] > zooms[2]);
}

TEST_CASE("RoomStage draws no Alto around an Alto with the focus nor around one alone: they are as large as without the drawing") {
  MachineFocusSpy focus;
  RoomStage       drawn(&focus, 2, ALTO);
  RoomStage       plain(&focus, 2, ALTO);
  open(IPAD_LANDSCAPE, 2, AltoPortrait::WHOLE, &drawn);
  open(IPAD_LANDSCAPE, 2, AltoPortrait::SCREEN, &plain);
  for (RoomStage* stage : { &drawn, &plain }) {
    stage->focus(1);
  }
  CHECK(drawn.placement() == plain.placement());
  CHECK(drawn.drawing().empty());
  for (RoomStage* stage : { &drawn, &plain }) {
    stage->toggleAlone(1);
  }
  CHECK(drawn.placement() == plain.placement());
  CHECK(drawn.drawing().empty());
}

TEST_CASE("RoomStage draws the only Alto of a room too, unless it is alone") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(IPAD_LANDSCAPE, 1, AltoPortrait::WITH_KEYBOARD, &stage);
  CHECK_FALSE(stage.drawing().empty());
  stage.toggleAlone(0);
  CHECK(stage.drawing().empty());
}

TEST_CASE("RoomStage gives the focus to a drawn Alto tapped anywhere on its drawing") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  open(IPAD_LANDSCAPE, 2, AltoPortrait::WHOLE, &stage);
  const PageRect base = stage.placement().framesOf(1).base();
  CHECK(stage.tap(PagePoint(base.midX(), base.midY())));
  CHECK(stage.focused() == 1);
}

TEST_CASE("RoomSchematic drops from the cable to the top of each Alto, or of the title bar above its screen where it shows") {
  for (const AltoPage& page : PAGES) {
    for (const int machines : ALTOS) {
      for (const AltoPortrait portrait : { AltoPortrait::SCREEN, AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
        for (const bool hasTitles : { false, true }) {
          MachineFocusSpy focus;
          RoomStage       stage(&focus, machines, ALTO);
          open(page, machines, portrait, &stage);
          stage.showWiring(true);
          stage.showTitleBars(hasTitles);
          const RoomSchematic         schematic = stage.schematic();
          const ScreenPlacement       placement = stage.placement();
          const std::vector<PageRect> drops     = schematic.drops();
          REQUIRE(drops.size() == (size_t) machines);
          for (int machine = 0; machine < machines; machine++) {
            const bool     isUnderItsTitle = hasTitles && portrait == AltoPortrait::SCREEN && !placement.hasTurnedTitle(machine);
            const PageRect top             = isUnderItsTitle ? placement.titleOf(machine) : placement.framesOf(machine).monitor();
            CHECK(drops[(size_t) machine].maxY() == doctest::Approx(top.minY()));
            for (const PlacedDevice& device : schematic.devices()) {
              CHECK_FALSE(drops[(size_t) machine].meets(device.frame()));
            }
          }
          CHECK(isInside(schematic.cableName()[0], page.rect()));
        }
      }
    }
  }
}

TEST_CASE("RoomStage goes to the overview when a drawing of the Altos is chosen, the one already chosen too, from an Alto with the focus or alone") {
  for (const AltoPortrait portrait : DRAWN) {
    for (const bool isAlone : { false, true }) {
      for (const AltoPortrait before : { AltoPortrait::SCREEN, portrait }) {
        MachineFocusSpy focus;
        RoomStage       stage(&focus, 2, ALTO);
        open(IPAD_LANDSCAPE, 2, before, &stage);
        stage.focus(1);
        if (isAlone) {
          stage.toggleAlone(1);
        }
        stage.choosePortrait(portrait);
        CHECK(stage.stop() == RoomStop::OVERVIEW);
        CHECK_FALSE(stage.focused().has_value());
        CHECK(focus.focuses().back() == MachineFocusSpy::OVERVIEW);
        CHECK_FALSE(stage.drawing().empty());
      }
    }
  }
}

TEST_CASE("RoomStage leaves the only Alto of a room no longer alone when a drawing of it is chosen, and with the focus") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(IPAD_LANDSCAPE, 1, AltoPortrait::SCREEN, &stage);
  stage.toggleAlone(0);
  stage.choosePortrait(AltoPortrait::WHOLE);
  CHECK(stage.stop() == RoomStop::FILL);
  CHECK(stage.focused() == 0);
  CHECK_FALSE(stage.drawing().empty());
}

TEST_CASE("RoomStage stays where it is when only the screens of the Altos are chosen, and when a drawing is chosen in the overview") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  open(IPAD_LANDSCAPE, 2, AltoPortrait::WHOLE, &stage);
  stage.choosePortrait(AltoPortrait::WITH_KEYBOARD);
  CHECK(focus.focuses().empty());
  stage.focus(1);
  stage.choosePortrait(AltoPortrait::SCREEN);
  CHECK(stage.focused() == 1);
  CHECK(stage.stop() == RoomStop::FILL);
}
