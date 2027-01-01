#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "host/panels/GeometryPrinting.hpp"
#include "host/room/ArrangementPages.hpp"
#include "host/room/LargeAlto.hpp"
#include "room/RoomStage.hpp"

#include <vector>


static const std::string OFF_THE_CABLE = "{\"label\": \"Typist\", \"drive0\": null, \"utilityPort\": \"hytype\"}";

static const std::vector<AltoPage>     PAGES     = { IPAD_LANDSCAPE, IPAD_PORTRAIT, IPAD_MINI_PORTRAIT, IPHONE_LANDSCAPE, IPHONE_PORTRAIT, WEB_RETINA, AltoPage(PageRect(0, 0, 1440, 800), ALTO, 1) };
static const std::vector<AltoPortrait> PORTRAITS = { AltoPortrait::SCREEN, AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE };

static std::string onTheCable(int machine) {
  const std::string devices = machine % 3 == 0 ? ", \"printer\": \"dover\", \"trident0\": \"blank T-300\"" : "";
  return "{\"label\": \"Client\", \"drive0\": null, \"hostAddress\": \"" + std::to_string(101 + machine) + "\"" + devices + "}";
}

static RoomWiring officeOf(int machines, int offTheCable) {
  std::string altos;
  for (int machine = 0; machine < machines; machine++) {
    altos += (machine > 0 ? ", " : "") + (machine == offTheCable ? OFF_THE_CABLE : onTheCable(machine));
  }
  return RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [" + altos + "]}"));
}

static bool isInside(const PageRect& rect, const PageRect& page) {
  const double pixel = 0.51;
  return rect.minX() >= page.minX() - pixel && rect.minY() >= page.minY() - pixel && rect.maxX() <= page.maxX() + pixel && rect.maxY() <= page.maxY() + pixel;
}

static bool covers(const PageRect& one, const PageRect& other) {
  const double pixel = 0.51;
  return one.minX() + pixel < other.maxX() && other.minX() + pixel < one.maxX() && one.minY() + pixel < other.maxY() && other.minY() + pixel < one.maxY();
}

static void open(const AltoPage& page, AltoPortrait portrait, const RoomWiring& wiring, RoomStage* stage) {
  stage->resize(page.rect(), page.rect(), 2);
  stage->showPanelButton(true);
  stage->drawAltosAs(portrait);
  stage->wire(wiring);
  stage->showWiring(true);
}

static void checkTheAltos(const ScreenPlacement& placed, const PageRect& panelButton, int machines, const PageRect& page) {
  for (int machine = 0; machine < machines; machine++) {
    REQUIRE(placed.shows(machine));
    const AltoFrames& frames = placed.framesOf(machine);
    CHECK(isInside(frames.group(), page));
    CHECK(isInside(frames.monitor(), frames.body()));
    CHECK(isInside(frames.screen(), frames.monitor()));
    CHECK_FALSE(frames.body().meets(panelButton));
    for (int other = 0; other < machine; other++) {
      CHECK_FALSE(covers(frames.group(), placed.framesOf(other).group()));
    }
  }
}

static void checkTheCable(const RoomSchematic& schematic, const ScreenPlacement& placed, int machines, int offTheCable, const PageRect& page) {
  REQUIRE(schematic.terminators().size() == 2);
  REQUIRE(schematic.drops().size() == (size_t) (machines - (offTheCable < machines ? 1 : 0)));
  std::vector<PageRect> lines = schematic.cable();
  for (const PageRect& terminator : schematic.terminators()) {
    lines.push_back(terminator);
  }
  for (const PageRect& drop : schematic.drops()) {
    lines.push_back(drop);
  }
  for (const PageRect& line : lines) {
    CHECK(isInside(line, page));
    for (int machine = 0; machine < machines; machine++) {
      CHECK_FALSE(covers(line, placed.framesOf(machine).body()));
      CHECK_FALSE(covers(line, placed.titleOf(machine)));
    }
  }
}

static void checkTheDevices(const RoomSchematic& schematic, const ScreenPlacement& placed, int machines, const PageRect& page) {
  for (const PlacedDevice& device : schematic.devices()) {
    CHECK(isInside(device.frame(), page));
    for (int machine = 0; machine < machines; machine++) {
      CHECK_FALSE(covers(device.icon(), placed.framesOf(machine).body()));
      CHECK_FALSE(covers(device.icon(), placed.titleOf(machine)));
    }
  }
}

TEST_CASE("RoomStage draws the cable, the Altos and their devices around an Alto with the focus as in the overview, on every page, off each other") {
  for (const AltoPage& page : PAGES) {
    for (const AltoPortrait portrait : PORTRAITS) {
      for (const int machines : { 2, 4, 7 }) {
        for (const int offTheCable : { 0, machines }) {
          for (const int focused : { 0, machines - 1 }) {
            MachineFocusSpy focus;
            RoomStage       stage(&focus, machines, ALTO);
            open(page, portrait, officeOf(machines, offTheCable), &stage);
            LargeAlto::show(focused, &stage);
            CAPTURE(page.rect().width());
            CAPTURE((int) portrait);
            CAPTURE(machines);
            CAPTURE(offTheCable);
            CAPTURE(focused);
            const ScreenPlacement placed    = stage.placement();
            const RoomSchematic   schematic = stage.schematic();
            checkTheAltos(placed, stage.panelButton(), machines, page.rect());
            checkTheCable(schematic, placed, machines, offTheCable, page.rect());
            checkTheDevices(schematic, placed, machines, page.rect());
          }
        }
      }
    }
  }
}

TEST_CASE("RoomStage shows the Alto with the focus larger than the others, drawn or not") {
  for (const AltoPortrait portrait : PORTRAITS) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 4, ALTO);
    open(IPAD_LANDSCAPE, portrait, officeOf(4, 4), &stage);
    const double inTheOverview = stage.placement().frameOf(1).width();
    LargeAlto::show(1, &stage);
    CHECK(stage.placement().frameOf(1).width() > inTheOverview);
    CHECK(stage.placement().frameOf(1).width() > 1.5 * stage.placement().frameOf(0).width());
    CHECK_FALSE(stage.placement().frameOf(0) == stage.placement().frameOf(1));
  }
}

TEST_CASE("RoomStage draws the devices, their lights, the sheets of the printers and what the HyTypes type with an Alto focused, and nothing around one alone") {
  for (const AltoPortrait portrait : { AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 3, ALTO);
    open(IPAD_LANDSCAPE, portrait, officeOf(3, 2), &stage);
    const size_t devices = stage.drawnDevices().size();
    const size_t lights  = stage.lights().size();
    REQUIRE(devices == 3);
    LargeAlto::show(1, &stage);
    CHECK(stage.hasNamesOnTheMonitors());
    CHECK_FALSE(stage.drawing().empty());
    CHECK(stage.drawnDevices().size() == devices);
    CHECK(stage.lights().size() == lights);
    CHECK(stage.printedSheets().size() == 2);
    CHECK(stage.typingPlaces().size() == 1);
    stage.toggleAlone(1);
    CHECK_FALSE(stage.hasNamesOnTheMonitors());
    CHECK(stage.drawing().empty());
    CHECK(stage.drawnDevices().empty());
    CHECK(stage.lights().empty());
  }
}

TEST_CASE("RoomSchematic runs one straight cable over an Alto with the focus and those in a row beside it, with a longer drop to the lower ones") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 6, ALTO);
  open(PAGES.back(), AltoPortrait::WHOLE, officeOf(6, 5), &stage);
  LargeAlto::show(2, &stage);
  const RoomSchematic schematic = stage.schematic();
  REQUIRE(schematic.cable().size() == 1);
  CHECK(schematic.drops()[2].minY() == schematic.drops()[0].minY());
  CHECK(schematic.drops()[0].height() > schematic.drops()[2].height());
  CHECK(schematic.transceivers()[2].midY() == schematic.transceivers()[0].midY());
}
