#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "host/panels/GeometryPrinting.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/RoomStage.hpp"

#include <vector>


static const std::string SERVER  = "{\"label\": \"Server\", \"drive0\": null, \"hostAddress\": \"3\", \"printer\": \"dover\", \"trident0\": \"blank T-300\"}";
static const std::string OFFLINE = "{\"label\": \"Offline\", \"drive0\": null}";

static std::string clientAt(const std::string& hostAddress) {
  return "{\"label\": \"Client\", \"drive0\": null, \"hostAddress\": \"" + hostAddress + "\"}";
}

static RoomWiring wiringOf(const std::string& machines) {
  return RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [" + machines + "]}"));
}

static void show(const RoomWiring& wiring, const AltoPage& page, RoomStage* stage) {
  stage->resize(page.rect(), page.rect(), 2);
  stage->wire(wiring);
  stage->showWiring(true);
}

static bool isInside(const PageRect& rect, const PageRect& page) {
  return rect.minX() >= page.minX() && rect.minY() >= page.minY() && rect.maxX() <= page.maxX() && rect.maxY() <= page.maxY();
}

TEST_CASE("RoomSchematic runs one cable over a row of Altos and drops from it to the title of each Alto on it, with a transceiver") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 3, ALTO);
  show(wiringOf(clientAt("101") + ", " + OFFLINE + ", " + clientAt("102")), IPAD_LANDSCAPE, &stage);
  const RoomSchematic   schematic = stage.schematic();
  const ScreenPlacement placement = stage.placement();
  REQUIRE(schematic.cable().size() == 1);
  REQUIRE(schematic.drops().size() == 2);
  REQUIRE(schematic.transceivers().size() == 2);
  CHECK(schematic.drops()[1].midX() == placement.frameOf(2).midX());
  CHECK(schematic.drops()[1].maxY() == placement.titleOf(2).minY());
  CHECK(schematic.drops()[1].minY() == schematic.cable()[0].minY());
  CHECK(schematic.transceivers()[1].midY() == schematic.cable()[0].midY());
  CHECK_FALSE(schematic.cableName()[0].meets(schematic.cable()[0]));
  CHECK(isInside(schematic.cableName()[0], IPAD_LANDSCAPE.rect()));
}

TEST_CASE("RoomSchematic joins the cable of each row at the left, so it is one cable") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 4, ALTO);
  show(wiringOf(clientAt("101") + ", " + clientAt("102") + ", " + clientAt("103") + ", " + clientAt("104")), IPHONE_PORTRAIT, &stage);
  const std::vector<PageRect> cable = stage.schematic().cable();
  REQUIRE(cable.size() == 3);
  CHECK(cable[2].minY() == cable[0].minY());
  CHECK(cable[2].maxY() == cable[1].maxY());
  CHECK(cable[2].minX() == cable[0].minX());
  for (int machine = 0; machine < 4; machine++) {
    CHECK_FALSE(stage.placement().frameOf(machine).meets(cable[1]));
    CHECK_FALSE(stage.placement().frameOf(machine).meets(cable[2]));
  }
}

TEST_CASE("RoomSchematic puts the devices of an Alto side by side under its screen, inside the page and off the button that opens the panel") {
  for (const AltoPage& page : { IPAD_LANDSCAPE, IPAD_PORTRAIT, IPAD_MINI_PORTRAIT, IPHONE_LANDSCAPE, IPHONE_PORTRAIT, WEB_RETINA }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 2, ALTO);
    stage.showPanelButton(true);
    show(wiringOf(clientAt("101") + ", " + SERVER), page, &stage);
    const std::vector<PlacedDevice> devices = stage.schematic().devices();
    const PageRect                  screen  = stage.placement().frameOf(1);
    REQUIRE(devices.size() == 2);
    CHECK(devices[0].device().kind() == DeviceKind::DOVER);
    CHECK(devices[1].device().kind() == DeviceKind::TRIDENT);
    CHECK(devices[0].wire().minY() == screen.maxY());
    CHECK(devices[0].frame().midX() + devices[1].frame().midX() == doctest::Approx(2 * screen.midX()));
    CHECK_FALSE(devices[0].icon().meets(devices[1].icon()));
    for (const PlacedDevice& device : devices) {
      CHECK(isInside(device.frame(), page.rect()));
      CHECK_FALSE(device.frame().meets(stage.panelButton()));
    }
  }
}

TEST_CASE("RoomSchematic names a device only where its name fits") {
  CHECK(PlacedDevice(AltoDevice(DeviceKind::TRIDENT, "Trident T-300"), PageRect(0, 0, 200, 267), 0, 2).hasName());
  CHECK_FALSE(PlacedDevice(AltoDevice(DeviceKind::TRIDENT, "Trident T-300"), PageRect(0, 0, 137, 183), 0, 2).hasName());
}

TEST_CASE("RoomSchematic of a room of two is only in the overview: with an Alto focused nothing is drawn and the screens are as without it") {
  MachineFocusSpy focus;
  RoomStage       wired(&focus, 2, ALTO);
  RoomStage       plain(&focus, 2, ALTO);
  show(wiringOf(clientAt("101") + ", " + SERVER), IPAD_LANDSCAPE, &wired);
  show(wiringOf(clientAt("101") + ", " + SERVER), IPAD_LANDSCAPE, &plain);
  plain.showWiring(false);
  CHECK(plain.schematic().cable().empty());
  CHECK(plain.schematic().cableName().empty());
  CHECK(plain.schematic().devices().empty());
  CHECK_FALSE(wired.placement() == plain.placement());
  wired.focus(1);
  plain.focus(1);
  CHECK(wired.placement() == plain.placement());
  CHECK(wired.schematic().cable().empty());
  CHECK(wired.schematic().devices().empty());
}

TEST_CASE("RoomSchematic puts the devices of the only Alto of a room under its screen too, at each stop but alone, inside the page and off the button that opens the panel") {
  for (const AltoPage& page : { IPAD_LANDSCAPE, IPAD_PORTRAIT, IPAD_MINI_PORTRAIT, IPHONE_LANDSCAPE, IPHONE_PORTRAIT, WEB_RETINA }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 1, ALTO);
    stage.showPanelButton(true);
    show(wiringOf(SERVER), page, &stage);
    for (const RoomStop stop : { RoomStop::FILL, RoomStop::WHOLE_PIXELS }) {
      if (stop == RoomStop::WHOLE_PIXELS && !stage.pinch()) {
        continue;
      }
      const std::vector<PlacedDevice> devices = stage.schematic().devices();
      REQUIRE(devices.size() == 2);
      CHECK(devices[0].wire().minY() == stage.placement().frameOf(0).maxY());
      CHECK(isInside(stage.placement().titleOf(0), page.rect()));
      for (const PlacedDevice& device : devices) {
        CHECK(isInside(device.frame(), page.rect()));
        CHECK_FALSE(device.frame().meets(stage.panelButton()));
      }
    }
    stage.toggleAlone(0);
    CHECK(stage.schematic().devices().empty());
  }
}

TEST_CASE("RoomStage is wired when its room has a cable or a device to draw, with one Alto or more") {
  MachineFocusSpy focus;
  for (const int machines : { 1, 2 }) {
    RoomStage stage(&focus, machines, ALTO);
    CHECK_FALSE(stage.isWired());
    stage.wire(wiringOf(SERVER));
    CHECK(stage.isWired());
  }
}

static void open(int machines, const AltoPage& page, RoomStage* stage) {
  stage->showPanelButton(true);
  stage->resize(page.rect(), page.rect(), 2);
  stage->wire(wiringOf(machines == 1 ? SERVER : clientAt("101") + ", " + SERVER));
}

TEST_CASE("RoomStage shows the wiring at first where its screens stay about as large as without it, with one Alto or more") {
  for (const int machines : { 1, 2 }) {
    MachineFocusSpy focus;
    RoomStage       roomy(&focus, machines, ALTO);
    RoomStage       tight(&focus, machines, ALTO);
    open(machines, IPAD_LANDSCAPE, &roomy);
    open(machines, IPHONE_LANDSCAPE, &tight);
    CHECK(roomy.isWiringShown());
    CHECK(roomy.schematic().devices().size() == 2);
    CHECK_FALSE(tight.isWiringShown());
    CHECK(tight.schematic().devices().empty());
  }
}

TEST_CASE("RoomStage goes by the page it has until someone chooses whether the wiring shows, and from then on by the choice") {
  for (const int machines : { 1, 2 }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, machines, ALTO);
    open(machines, IPHONE_LANDSCAPE, &stage);
    stage.resize(IPAD_LANDSCAPE.rect(), IPAD_LANDSCAPE.rect(), 2);
    CHECK(stage.isWiringShown());
    stage.showWiring(false);
    CHECK_FALSE(stage.isWiringShown());
    CHECK(stage.schematic().devices().empty());
    stage.showWiring(true);
    stage.resize(IPHONE_LANDSCAPE.rect(), IPHONE_LANDSCAPE.rect(), 2);
    CHECK(stage.isWiringShown());
    CHECK(stage.schematic().devices().size() == 2);
  }
}

TEST_CASE("RoomStage says that the wiring shows while an Alto is focused too, as it comes back in the overview") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  open(2, IPAD_LANDSCAPE, &stage);
  stage.focus(1);
  CHECK(stage.isWiringShown());
  CHECK(stage.schematic().devices().empty());
}

TEST_CASE("RoomStage shows no wiring in a room with nothing to draw") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  stage.resize(IPAD_LANDSCAPE.rect(), IPAD_LANDSCAPE.rect(), 2);
  CHECK_FALSE(stage.isWiringShown());
}
