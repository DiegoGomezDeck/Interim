#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "fakes/SameScreens.hpp"
#include "host/panels/GeometryPrinting.hpp"
#include "host/room/ArrangementPages.hpp"
#include "host/room/LargeAlto.hpp"
#include "room/RoomStage.hpp"

#include <algorithm>
#include <vector>


static const std::string SERVER  = "{\"label\": \"Server\", \"drive0\": null, \"hostAddress\": \"3\", \"printer\": \"dover\", \"trident0\": \"blank T-300\"}";
static const std::string RUN     = "{\"label\": \"Run\", \"drive0\": null, \"printer\": \"dover\", \"trident0\": \"blank T-300\"}";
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

static bool isPluggedInto(const PageRect& screen, const PlacedDevice& device) {
  const PageRect wire     = device.wire();
  const bool     isUnder  = wire.minY() == screen.maxY() && wire.minX() >= screen.minX() && wire.maxX() <= screen.maxX();
  const bool     isBeside = wire.minX() == screen.maxX() && wire.minY() >= screen.minY() && wire.maxY() <= screen.maxY();
  return isUnder || isBeside;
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

static bool isBetweenTheEdgesOf(const PageRect& cable, const PageRect& line) {
  const bool isAlong = line.minY() == cable.minY() + 1 && line.maxY() == cable.maxY() - 1 && line.minX() > cable.minX() && line.maxX() < cable.maxX();
  const bool isDown  = line.minX() == cable.minX() + 1 && line.maxX() == cable.maxX() - 1 && line.minY() > cable.minY() && line.maxY() < cable.maxY();
  return isAlong || isDown;
}

TEST_CASE("RoomSchematic has a thin line inside the black of its whole cable, over no transceiver nor terminator") {
  for (const AltoPage& page : { IPAD_LANDSCAPE, IPHONE_PORTRAIT }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 4, ALTO);
    show(wiringOf(clientAt("101") + ", " + clientAt("102") + ", " + OFFLINE + ", " + clientAt("103")), page, &stage);
    const RoomSchematic         schematic = stage.schematic();
    const std::vector<PageRect> cable     = schematic.cable();
    double                      length    = 0;
    CHECK(schematic.signalLine().size() >= cable.size());
    for (const PageRect& line : schematic.signalLine()) {
      CHECK(std::any_of(cable.begin(), cable.end(), [&line](const PageRect& piece) { return isBetweenTheEdgesOf(piece, line); }));
      for (const PageRect& transceiver : schematic.transceivers()) {
        CHECK_FALSE(line.meets(transceiver));
      }
      for (const PageRect& terminator : schematic.terminators()) {
        CHECK_FALSE(line.meets(terminator));
      }
      length += std::max(line.width(), line.height());
    }
    double whole = 0;
    for (const PageRect& piece : cable) {
      whole += std::max(piece.width(), piece.height()) - 2;
    }
    CHECK(length == doctest::Approx(whole - 3 * 14 - 2 * 15));
  }
}

TEST_CASE("RoomSchematic has no line of a cable where there is no cable") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  show(wiringOf(RUN), IPAD_LANDSCAPE, &stage);
  CHECK(stage.schematic().signalLine().empty());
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

static std::string clientsOnTheCable(int machines) {
  std::string clients = clientAt("101");
  for (int machine = 1; machine < machines; machine++) {
    clients += ", " + clientAt("10" + std::to_string(machine + 1));
  }
  return clients;
}

TEST_CASE("RoomSchematic ends the cable of one row with a terminator at each end, larger than a transceiver") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  show(wiringOf(clientsOnTheCable(2)), IPAD_LANDSCAPE, &stage);
  const RoomSchematic         schematic   = stage.schematic();
  const PageRect              cable       = schematic.cable()[0];
  const std::vector<PageRect> terminators = schematic.terminators();
  REQUIRE(terminators.size() == 2);
  CHECK(terminators[0].minX() == cable.minX());
  CHECK(terminators[1].maxX() == cable.maxX());
  for (const PageRect& terminator : terminators) {
    CHECK(terminator.midY() == cable.midY());
    CHECK(terminator.width() == terminator.height());
    CHECK(terminator.width() > schematic.transceivers()[0].width());
  }
}

static double endOf(const ScreenPlacement& placement, int machine) {
  return std::max(placement.framesOf(machine).monitor().maxX(), placement.titleOf(machine).maxX());
}

static double startOf(const ScreenPlacement& placement, int machine) {
  return std::min(placement.framesOf(machine).monitor().minX(), placement.titleOf(machine).minX());
}

TEST_CASE("RoomSchematic starts and ends the cable level with the first and the last Alto on it, not at the edges of the page") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 3, ALTO);
  show(wiringOf(clientsOnTheCable(2) + ", " + OFFLINE), AltoPage(PageRect(0, 0, 2600, 834), ALTO, 2), &stage);
  for (const AltoPortrait portrait : { AltoPortrait::SCREEN, AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    stage.drawAltosAs(portrait);
    const PageRect cable = stage.schematic().cable()[0];
    CHECK(cable.minX() == doctest::Approx(startOf(stage.placement(), 0)));
    CHECK(cable.maxX() == doctest::Approx(endOf(stage.placement(), 1)));
  }
}

static bool isOverTheColumnOf(const ScreenPlacement& placement, int machine, const PageRect& terminator) {
  const PageRect body  = placement.framesOf(machine).body();
  const double   start = std::min(body.minX(), startOf(placement, machine));
  const double   end   = std::max(body.maxX(), endOf(placement, machine));
  return terminator.minX() < end && terminator.maxX() > start;
}

TEST_CASE("RoomSchematic keeps the terminator off the column of the Alto that follows the last one on the cable and is not on it") {
  for (const AltoPage& page : { IPAD_LANDSCAPE, IPAD_PORTRAIT, IPAD_MINI_PORTRAIT, IPHONE_LANDSCAPE, IPHONE_PORTRAIT, WEB_RETINA }) {
    for (const int connected : { 1, 2, 3, 4, 5 }) {
      MachineFocusSpy focus;
      RoomStage       stage(&focus, connected + 1, ALTO);
      show(wiringOf(clientsOnTheCable(connected) + ", " + OFFLINE), page, &stage);
      for (const AltoPortrait portrait : { AltoPortrait::SCREEN, AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
        stage.drawAltosAs(portrait);
        const ScreenPlacement placement = stage.placement();
        if (placement.topOf(connected) != placement.topOf(connected - 1)) {
          continue;
        }
        CHECK_FALSE(isOverTheColumnOf(placement, connected, stage.schematic().terminators().back()));
      }
    }
  }
}

TEST_CASE("RoomSchematic takes the cable through every row, joined at the left and at the right by turns, with a terminator only at each of its two ends") {
  for (const int rows : { 2, 3, 4, 5 }) {
    const PageRect  page(0, 0, 230, rows * 300);
    MachineFocusSpy focus;
    RoomStage       stage(&focus, rows, ALTO);
    show(wiringOf(clientsOnTheCable(rows)), AltoPage(page, ALTO, 2), &stage);
    const std::vector<PageRect> cable       = stage.schematic().cable();
    const std::vector<PageRect> terminators = stage.schematic().terminators();
    REQUIRE(cable.size() == (size_t) (2 * rows - 1));
    REQUIRE(terminators.size() == 2);
    for (int row = 0; row + 1 < rows; row++) {
      const PageRect riser = cable[(size_t) (rows + row)];
      const PageRect upper = cable[(size_t) row];
      const PageRect lower = cable[(size_t) (row + 1)];
      CHECK(riser.minY() == upper.minY());
      CHECK(riser.maxY() == lower.maxY());
      for (const PageRect& joined : { upper, lower }) {
        CHECK((row % 2 == 0 ? riser.minX() == joined.minX() : riser.maxX() == joined.maxX()));
      }
      for (int machine = 0; machine < rows; machine++) {
        CHECK_FALSE(stage.placement().framesOf(machine).body().meets(riser));
        CHECK_FALSE(stage.placement().titleOf(machine).meets(riser));
      }
    }
    CHECK(terminators[0].maxX() == cable[0].maxX());
    CHECK(terminators[0].midY() == cable[0].midY());
    const PageRect last = cable[(size_t) (rows - 1)];
    CHECK(terminators[1].midY() == last.midY());
    CHECK((rows % 2 == 0 ? terminators[1].maxX() == last.maxX() : terminators[1].minX() == last.minX()));
  }
}

TEST_CASE("RoomSchematic ends the cable of two rows with a terminator at the right of each, as they are joined at the left") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 4, ALTO);
  show(wiringOf(clientsOnTheCable(4)), IPHONE_PORTRAIT, &stage);
  const std::vector<PageRect> cable       = stage.schematic().cable();
  const std::vector<PageRect> terminators = stage.schematic().terminators();
  REQUIRE(terminators.size() == 2);
  for (size_t row = 0; row < terminators.size(); row++) {
    CHECK(terminators[row].maxX() == cable[row].maxX());
    CHECK(terminators[row].midY() == cable[row].midY());
  }
}

TEST_CASE("RoomSchematic keeps the terminators inside the page and off the screens, the transceivers, the name of the cable and the button that opens the panel") {
  for (const AltoPage& page : { IPAD_LANDSCAPE, IPAD_PORTRAIT, IPAD_MINI_PORTRAIT, IPHONE_LANDSCAPE, IPHONE_PORTRAIT, WEB_RETINA }) {
    for (const int machines : { 1, 2, 3, 4 }) {
      MachineFocusSpy focus;
      RoomStage       stage(&focus, machines, ALTO);
      stage.showPanelButton(true);
      show(wiringOf(clientsOnTheCable(machines)), page, &stage);
      const RoomSchematic schematic = stage.schematic();
      CHECK(isInside(schematic.cableName()[0], page.rect()));
      REQUIRE(schematic.terminators().size() == 2);
      for (const PageRect& transceiver : schematic.transceivers()) {
        CHECK_FALSE(schematic.cableName()[0].meets(transceiver));
      }
      for (const PageRect& piece : schematic.cable()) {
        CHECK(isInside(piece, page.rect()));
        CHECK_FALSE(piece.meets(stage.panelButton()));
      }
      for (const PageRect& terminator : schematic.terminators()) {
        CHECK(isInside(terminator, page.rect()));
        CHECK_FALSE(terminator.meets(schematic.cableName()[0]));
        CHECK_FALSE(terminator.meets(stage.panelButton()));
        for (int machine = 0; machine < machines; machine++) {
          CHECK_FALSE(terminator.meets(stage.placement().frameOf(machine)));
          CHECK_FALSE(terminator.meets(schematic.transceivers()[(size_t) machine]));
        }
      }
    }
  }
}

TEST_CASE("RoomSchematic has no terminators in a room without a cable") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  show(wiringOf(RUN), IPAD_LANDSCAPE, &stage);
  CHECK(stage.schematic().terminators().empty());
}

TEST_CASE("RoomSchematic puts the devices of an Alto side by side under its screen or beside it, inside the page and off the button that opens the panel") {
  for (const AltoPage& page : { IPAD_LANDSCAPE, IPAD_PORTRAIT, IPAD_MINI_PORTRAIT, IPHONE_LANDSCAPE, IPHONE_PORTRAIT, WEB_RETINA }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 2, ALTO);
    stage.showPanelButton(true);
    show(wiringOf(clientAt("101") + ", " + SERVER), page, &stage);
    const std::vector<PlacedDevice> devices = stage.schematic().devices();
    const PageRect                  screen  = stage.placement().frameOf(1);
    REQUIRE(devices.size() == 2);
    CHECK(devices[0].device().kind() == DeviceKind::DOVER);
    CHECK(devices[1].device().kind() == DeviceKind::TRIDENT_T300);
    CHECK(isPluggedInto(screen, devices[0]));
    CHECK(isPluggedInto(screen, devices[1]));
    CHECK_FALSE(devices[0].icon().meets(devices[1].icon()));
    for (const PlacedDevice& device : devices) {
      CHECK(isInside(device.frame(), page.rect()));
      CHECK_FALSE(device.frame().meets(stage.panelButton()));
    }
  }
}

static const int INK   = 0x121417;
static const int WHITE = 0xffffff;

static bool isBox(const DrawnBox& box, const PageRect& rect, double corner, int color, double edge) {
  return box.rect() == rect && box.corner() == corner && box.color() == color && box.edge() == edge;
}

static PageRect around(const PageRect& rect) {
  return PageRect(rect.minX() - 1, rect.minY() - 1, rect.width() + 2, rect.height() + 2);
}

TEST_CASE("RoomSchematic draws a device as its wire in ink and the box of its icon, white with an edge of ink, each over a white halo") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  show(wiringOf("{\"label\": \"Run\", \"drive0\": null, \"printer\": \"dover\"}"), IPAD_LANDSCAPE, &stage);
  const RoomSchematic         schematic = stage.schematic();
  const std::vector<DrawnBox> boxes     = schematic.boxes();
  REQUIRE(schematic.devices().size() == 1);
  const PlacedDevice device = schematic.devices()[0];
  REQUIRE(boxes.size() == 4);
  CHECK(isBox(boxes[0], around(device.wire()), 0, WHITE, 0));
  CHECK(isBox(boxes[1], device.wire(), 0, INK, 0));
  CHECK(isBox(boxes[2], around(device.icon()), 9, WHITE, 0));
  CHECK(isBox(boxes[3], device.icon(), 8, WHITE, 2));
}

TEST_CASE("RoomSchematic draws the drops, over them the cable with its terminators and over these the transceivers, and no halo cuts the ink of its own group") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  show(wiringOf(clientsOnTheCable(2)), IPAD_LANDSCAPE, &stage);
  const RoomSchematic         schematic = stage.schematic();
  const std::vector<DrawnBox> boxes     = schematic.boxes();
  REQUIRE(boxes.size() == 14);
  CHECK(isBox(boxes[0], around(schematic.drops()[0]), 0, WHITE, 0));
  CHECK(isBox(boxes[1], around(schematic.drops()[1]), 0, WHITE, 0));
  CHECK(isBox(boxes[2], schematic.drops()[0], 0, INK, 0));
  CHECK(isBox(boxes[3], schematic.drops()[1], 0, INK, 0));
  CHECK(isBox(boxes[4], around(schematic.cable()[0]), 0, WHITE, 0));
  CHECK(isBox(boxes[5], around(schematic.terminators()[0]), 0, WHITE, 0));
  CHECK(isBox(boxes[6], around(schematic.terminators()[1]), 0, WHITE, 0));
  CHECK(isBox(boxes[7], schematic.cable()[0], 0, INK, 0));
  CHECK(isBox(boxes[8], schematic.terminators()[0], 0, INK, 0));
  CHECK(isBox(boxes[9], schematic.terminators()[1], 0, INK, 0));
  CHECK(isBox(boxes[10], around(schematic.transceivers()[0]), 4, WHITE, 0));
  CHECK(isBox(boxes[11], schematic.transceivers()[0], 3, WHITE, 2));
  CHECK(isBox(boxes[12], around(schematic.transceivers()[1]), 4, WHITE, 0));
  CHECK(isBox(boxes[13], schematic.transceivers()[1], 3, WHITE, 2));
}

TEST_CASE("RoomSchematic draws no boxes in a room with nothing plugged in") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  show(wiringOf(OFFLINE + ", " + OFFLINE), IPAD_LANDSCAPE, &stage);
  CHECK(stage.schematic().boxes().empty());
}

TEST_CASE("RoomSchematic names a device only where its name fits") {
  CHECK(PlacedDevice(AltoDevice(DeviceKind::TRIDENT_T300, "Trident T-300"), AltoFrames::ofTheScreen(PageRect(0, 0, 200, 267)), 0, 2, false).hasName());
  CHECK_FALSE(PlacedDevice(AltoDevice(DeviceKind::TRIDENT_T300, "Trident T-300"), AltoFrames::ofTheScreen(PageRect(0, 0, 137, 183)), 0, 2, false).hasName());
}

TEST_CASE("RoomSchematic puts the devices of the only Alto of a room by its screen too, at each stop but alone, inside the page and off the button that opens the panel") {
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
      CHECK(isPluggedInto(stage.placement().frameOf(0), devices[0]));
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

static AltoPage tightFor(int machines) {
  return AltoPage(PageRect(0, 0, machines * 120, 170), ALTO, 2);
}

static void open(int machines, const AltoPage& page, RoomStage* stage) {
  stage->showPanelButton(true);
  stage->resize(page.rect(), page.rect(), 2);
  stage->wire(wiringOf(machines == 1 ? RUN : clientAt("101") + ", " + SERVER));
}

TEST_CASE("RoomStage shows the wiring at first on every page, also where its screens get smaller or lose their whole pixels, with one Alto or more") {
  for (const int machines : { 1, 2 }) {
    for (const AltoPage& page : { IPAD_LANDSCAPE, tightFor(machines), IPHONE_PORTRAIT, IPHONE_LANDSCAPE }) {
      MachineFocusSpy focus;
      RoomStage       stage(&focus, machines, ALTO);
      open(machines, page, &stage);
      CHECK(stage.isWiringShown());
      CHECK(stage.schematic().devices().size() == 2);
    }
  }
}

TEST_CASE("RoomStage puts the devices beside the screens where under them they would take their whole pixels, inside the page and off the button that opens the panel") {
  for (const int machines : { 1, 2 }) {
    for (const double pixelsPerPoint : { 1, 2 }) {
      const PageRect  page(0, 0, machines * (ALTO.width() + 200), ALTO.height() + 50);
      MachineFocusSpy focus;
      RoomStage       stage(&focus, machines, ALTO);
      open(machines, AltoPage(page, ALTO, pixelsPerPoint), &stage);
      stage.resize(page, page, pixelsPerPoint);
      CHECK(stage.isWiringShown());
      CHECK(stage.placement().zoom() == 1);
      const std::vector<PlacedDevice> devices = stage.schematic().devices();
      const PageRect                  screen  = stage.placement().frameOf(machines - 1);
      REQUIRE(devices.size() == 2);
      CHECK(devices[0].wire().minX() == screen.maxX());
      CHECK(devices[0].frame().midY() + devices[1].frame().midY() == doctest::Approx(2 * screen.midY()));
      CHECK_FALSE(devices[0].frame().meets(devices[1].frame()));
      for (const PlacedDevice& device : devices) {
        CHECK_FALSE(device.hasName());
        CHECK(isInside(device.frame(), page));
        CHECK_FALSE(device.frame().meets(stage.panelButton()));
      }
    }
  }
}

TEST_CASE("RoomStage draws the devices of the only Alto of a room at first on an 11-inch iPad in landscape, its screen still at whole pixels") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(1, IPAD_LANDSCAPE, &stage);
  CHECK(stage.schematic().devices().size() == 2);
  CHECK(stage.placement().zoom() == 1);
}

TEST_CASE("RoomStage hides and shows the wiring as chosen, on whatever page") {
  for (const int machines : { 1, 2 }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, machines, ALTO);
    open(machines, IPAD_LANDSCAPE, &stage);
    stage.showWiring(false);
    CHECK_FALSE(stage.isWiringShown());
    CHECK(stage.schematic().devices().empty());
    stage.resize(tightFor(machines).rect(), tightFor(machines).rect(), 2);
    CHECK_FALSE(stage.isWiringShown());
    stage.showWiring(true);
    CHECK(stage.isWiringShown());
    CHECK(stage.schematic().devices().size() == 2);
  }
}

TEST_CASE("RoomStage shows the wiring while an Alto is focused too, and says so while one is alone, as it comes back") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  open(2, IPAD_LANDSCAPE, &stage);
  LargeAlto::show(1, &stage);
  CHECK(stage.isWiringShown());
  CHECK(stage.schematic().devices().size() == 2);
  stage.toggleAlone(1);
  CHECK(stage.isWiringShown());
  CHECK(stage.schematic().devices().empty());
}

TEST_CASE("RoomStage shows no wiring in a room with nothing to draw") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  stage.resize(IPAD_LANDSCAPE.rect(), IPAD_LANDSCAPE.rect(), 2);
  CHECK_FALSE(stage.isWiringShown());
}
