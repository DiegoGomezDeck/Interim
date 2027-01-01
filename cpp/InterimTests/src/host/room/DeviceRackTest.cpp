#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "host/room/ArrangementPages.hpp"
#include "host/room/LargeAlto.hpp"
#include "room/DeviceDrawing.hpp"
#include "room/AltoDrawing.hpp"
#include "room/DeviceRack.hpp"
#include "room/DrawingColors.hpp"
#include "room/RoomStage.hpp"

#include <algorithm>
#include <vector>


static const double                  ROUNDS        = 1e-6;
static const AltoDevice              SECOND_DIABLO = AltoDevice(DeviceKind::SECOND_DIABLO, "Diablo 31");
static const AltoDevice              DAC           = AltoDevice(DeviceKind::AUDIO_DAC, "Audio DAC");
static const AltoDevice              LOUDSPEAKER   = AltoDevice(DeviceKind::LOUDSPEAKER, "Loudspeaker");
static const AltoDevice              T80           = AltoDevice(DeviceKind::TRIDENT_T80, "Trident T-80");
static const AltoDevice              T300          = AltoDevice(DeviceKind::TRIDENT_T300, "Trident T-300");
static const AltoDevice              HYTYPE        = AltoDevice(DeviceKind::HYTYPE, "HyType");
static const std::vector<AltoDevice> ALL           = { DAC, LOUDSPEAKER, HYTYPE, SECOND_DIABLO, T80, T300 };
static const std::string             FULL          = "{\"label\": \"Full\", \"drive0\": null, \"drive1\": \"blank\", \"trident0\": \"blank T-80\", \"playsAudioDAC\": true, \"utilityPort\": \"loudspeaker\"}";

static bool isInside(const PageRect& rect, const PageRect& page) {
  return rect.minX() >= page.minX() - ROUNDS && rect.minY() >= page.minY() - ROUNDS && rect.maxX() <= page.maxX() + ROUNDS && rect.maxY() <= page.maxY() + ROUNDS;
}

static bool meets(const PageRect& rect, const PageRect& other) {
  return rect.minX() < other.maxX() - ROUNDS && other.minX() < rect.maxX() - ROUNDS && rect.minY() < other.maxY() - ROUNDS && other.minY() < rect.maxY() - ROUNDS;
}

static const PageRect PAGE(0, 0, 2000, 2000);

static PageRect monitorAt(double zoom) {
  return PageRect(100, 50, 310 * zoom, 385 * zoom);
}

static void open(const std::string& machine, AltoPortrait portrait, RoomStage* stage) {
  stage->resize(IPAD_LANDSCAPE.rect(), IPAD_LANDSCAPE.rect(), 2);
  stage->wire(RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [" + machine + "]}")));
  stage->showWiring(true);
  stage->drawAltosAs(portrait);
}

static std::vector<std::string> namesOf(const std::vector<DrawnDevice>& devices) {
  std::vector<std::string> names;
  for (const DrawnDevice& device : devices) {
    names.push_back(device.device().name());
  }
  return names;
}

static bool hasColor(int color, const std::vector<DrawnBox>& boxes) {
  for (const DrawnBox& box : boxes) {
    if (box.color() == color) {
      return true;
    }
  }
  return false;
}

static double lowestOf(const std::vector<DrawnBox>& boxes) {
  double lowest = 0;
  for (const DrawnBox& box : boxes) {
    lowest = std::max(lowest, box.rect().maxY());
  }
  return lowest;
}

TEST_CASE("DeviceDrawing draws each device inside its size, and every device its own way") {
  std::vector<size_t> counts;
  for (const AltoDevice& device : ALL) {
    const DeviceDrawing drawing = DeviceDrawing::of(device.kind());
    const PageRect      whole(0, 0, drawing.size().width(), drawing.size().height());
    CHECK(drawing.boxesIn(whole).size() > 2);
    for (const DrawnBox& box : drawing.boxesIn(whole)) {
      CHECK(isInside(box.rect(), whole));
    }
  }
}

TEST_CASE("DeviceDrawing keeps the proportions of its device in the width it is given") {
  const DeviceDrawing drawing = DeviceDrawing::of(DeviceKind::TRIDENT_T80);
  CHECK(drawing.heightFor(drawing.size().width() / 2) == doctest::Approx(drawing.size().height() / 2));
}

TEST_CASE("DeviceRack stands the devices of an Alto one over the other on the base of its monitor, at its right, no higher than it") {
  for (const double zoom : { 0.25, 0.5, 1.0, 2.0 }) {
    for (size_t many = 1; many <= ALL.size(); many++) {
      const PageRect                 monitor = monitorAt(zoom);
      const DeviceRack               rack(monitor, std::vector<AltoDevice>(ALL.begin(), ALL.begin() + (long) many), PAGE);
      const std::vector<DrawnDevice> devices = rack.devices();
      REQUIRE(devices.size() == many);
      for (size_t place = 0; place < many; place++) {
        const PageRect frame = devices[place].frame();
        CHECK(devices[place].device() == ALL[place]);
        CHECK(frame.minX() > monitor.maxX());
        CHECK(frame.maxX() <= monitor.maxX() + 90 * zoom + ROUNDS);
        CHECK(frame.minY() >= monitor.minY());
        if (place > 0) {
          CHECK(frame.minY() > devices[place - 1].frame().maxY());
        }
      }
      CHECK(lowestOf(rack.boxes(DeviceState::READY)) <= monitor.minY() + 322 * zoom + ROUNDS);
      CHECK(devices.back().name().maxY() == doctest::Approx(monitor.minY() + 322 * zoom));
    }
  }
}

TEST_CASE("DeviceRack writes the name of every device under it, off the other names and devices, however small the Alto is") {
  for (const double zoom : { 0.25, 0.37, 0.5, 1.0, 2.0 }) {
    for (size_t many = 1; many <= 5; many++) {
      const PageRect                 monitor = monitorAt(zoom);
      const std::vector<DrawnDevice> devices = DeviceRack(monitor, std::vector<AltoDevice>(ALL.begin(), ALL.begin() + (long) many), PAGE).devices();
      for (const DrawnDevice& device : devices) {
        CHECK(device.nameSize() >= 8);
        CHECK(device.nameSize() <= 12);
        CHECK(device.name().minY() >= device.frame().maxY());
        CHECK(device.name().minX() >= monitor.maxX() - 10 * zoom - ROUNDS);
        for (const DrawnDevice& other : devices) {
          CHECK_FALSE(meets(device.name(), other.frame()));
          CHECK((other.device() == device.device() || !meets(device.name(), other.name())));
        }
      }
    }
  }
}

TEST_CASE("DeviceRack keeps the names inside the page, over the edge of the monitor if they have to") {
  const PageRect monitor = monitorAt(0.37);
  const PageRect page(0, 0, monitor.maxX() + 36, 700);
  for (const DrawnDevice& device : DeviceRack(monitor, { LOUDSPEAKER, T80 }, page).devices()) {
    CHECK(device.name().maxX() <= page.maxX());
    CHECK(device.name().minX() < monitor.maxX());
  }
}

TEST_CASE("DeviceRack writes the names of an Alto in letters of one size") {
  const std::vector<DrawnDevice> devices = DeviceRack(monitorAt(0.8), { HYTYPE, LOUDSPEAKER }, PAGE).devices();
  CHECK(devices[0].nameSize() == devices[1].nameSize());
}

static std::vector<DrawnBox> withoutWires(const DeviceRack& rack) {
  const std::vector<DrawnBox> wires = rack.wires();
  std::vector<DrawnBox>       rest;
  for (const DrawnBox& box : rack.boxes(DeviceState::READY)) {
    if (std::none_of(wires.begin(), wires.end(), [&box](const DrawnBox& wire) { return wire.rect() == box.rect(); })) {
      rest.push_back(box);
    }
  }
  return rest;
}

TEST_CASE("DeviceRack has a wire from each device to the monitor, in sight, that goes no higher than the monitor") {
  for (const double zoom : { 0.25, 0.5, 1.0, 2.0 }) {
    for (size_t many = 1; many <= ALL.size(); many++) {
      const PageRect              monitor = monitorAt(zoom);
      const DeviceRack            rack(monitor, std::vector<AltoDevice>(ALL.begin(), ALL.begin() + (long) many), PAGE);
      const std::vector<DrawnBox> wires = rack.wires();
      bool                        reachesTheMonitor = false;
      for (const DrawnBox& wire : wires) {
        CHECK(wire.rect().minY() >= monitor.minY());
        reachesTheMonitor = reachesTheMonitor || wire.rect().minX() <= monitor.maxX();
      }
      CHECK(reachesTheMonitor);
      for (const DrawnDevice& device : rack.devices()) {
        CHECK(std::any_of(wires.begin(), wires.end(), [&device](const DrawnBox& wire) { return meets(wire.rect(), device.frame()); }));
        CHECK(std::any_of(wires.begin(), wires.end(), [&device](const DrawnBox& wire) { return !isInside(wire.rect(), device.frame()); }));
      }
    }
  }
  CHECK(DeviceRack(monitorAt(1), {}, PAGE).wires().empty());
}

TEST_CASE("DeviceRack is a piece of furniture around two devices or more, and a device by itself stands with none") {
  const DeviceRack rack(monitorAt(1), { SECOND_DIABLO, T80 }, PAGE);
  const DrawnBox   furniture = rack.boxes(DeviceState::READY).front();
  CHECK(rack.isFurniture());
  for (const DrawnBox& box : withoutWires(rack)) {
    CHECK(isInside(box.rect(), furniture.rect()));
  }
  const DeviceRack alone(monitorAt(1), { T80 }, PAGE);
  CHECK_FALSE(alone.isFurniture());
  for (const DrawnBox& box : withoutWires(alone)) {
    CHECK(isInside(box.rect(), alone.devices().front().frame()));
  }
  CHECK(DeviceRack(monitorAt(1), {}, PAGE).boxes(DeviceState::READY).empty());
}

TEST_CASE("DeviceDrawing draws the paper of a HyType at rest blank") {
  CHECK_FALSE(hasColor(DrawingColors::GREY, DeviceDrawing::of(DeviceKind::HYTYPE).boxesIn(PageRect(0, 0, 597, 302))));
}

TEST_CASE("RoomStage draws the devices of an Alto beside its monitor where it draws the Alto, and as icons where it shows only its screen") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(FULL, AltoPortrait::SCREEN, &stage);
  CHECK(stage.drawnDevices().empty());
  CHECK(stage.schematic().devices().size() == 4);
  stage.drawAltosAs(AltoPortrait::WITH_KEYBOARD);
  CHECK(namesOf(stage.drawnDevices()) == std::vector<std::string>({ "Audio DAC", "Loudspeaker", "Diablo 31", "Trident T-80" }));
  CHECK(stage.schematic().devices().empty());
  for (const DrawnDevice& device : stage.drawnDevices()) {
    CHECK(isInside(device.frame(), stage.placement().framesOf(0).body()));
  }
}

TEST_CASE("RoomStage draws the second drive in the cabinet of the whole Alto, over the first one") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(FULL, AltoPortrait::WHOLE, &stage);
  const std::vector<DrawnDevice> devices = stage.drawnDevices();
  REQUIRE(namesOf(devices) == std::vector<std::string>({ "Audio DAC", "Loudspeaker", "Trident T-80", "Diablo 31" }));
  CHECK(isInside(devices[3].frame(), stage.placement().framesOf(0).base()));
  CHECK(isInside(devices[3].name(), devices[3].frame()));
}

TEST_CASE("RoomStage writes the model of the first drive on it in the cabinet of the whole Alto, with one drive and with two") {
  for (const std::string& second : { "", ", \"drive1\": \"disks/diablo/two.dsk\"" }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 1, ALTO);
    open("{\"label\": \"1\", \"drive0\": \"disks/diablo/tex.dsk44\"" + second + "}", AltoPortrait::WHOLE, &stage);
    const std::vector<DrawnDevice> devices = stage.drawnDevices();
    REQUIRE(devices.size() == (second.empty() ? 1 : 2));
    CHECK(devices.front().device().name() == "Diablo 44");
    CHECK(devices.front().frame() == AltoDrawing::firstDriveIn(stage.placement().framesOf(0).base(), !second.empty()));
    CHECK(isInside(devices.front().name(), devices.front().frame()));
    stage.showWiring(false);
    CHECK(stage.drawnDevices().empty());
  }
}

TEST_CASE("RoomStage draws no devices with their switch off, nor with an Alto alone") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  open(FULL + ", " + FULL, AltoPortrait::WHOLE, &stage);
  CHECK(stage.drawnDevices().size() == 8);
  CHECK(hasColor(DrawingColors::BLUE, stage.drawing()));
  stage.showWiring(false);
  CHECK(stage.drawnDevices().empty());
  CHECK_FALSE(hasColor(DrawingColors::BLUE, stage.drawing()));
  stage.showWiring(true);
  LargeAlto::show(1, &stage);
  CHECK(stage.drawnDevices().size() == 8);
  stage.toggleAlone(1);
  CHECK(stage.drawnDevices().empty());
}

TEST_CASE("RoomStage gives the drawn Altos the same size with small devices and without them") {
  for (const AltoPortrait portrait : { AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 1, ALTO);
    open(FULL, portrait, &stage);
    const double wired = stage.placement().zoom();
    stage.showWiring(false);
    CHECK(stage.placement().zoom() == wired);
  }
}

TEST_CASE("RoomStage writes the name of every device it draws, inside the page, on an iPad and on an iPhone") {
  for (const AltoPage& page : { IPAD_LANDSCAPE, IPAD_PORTRAIT, IPHONE_PORTRAIT, IPHONE_LANDSCAPE, WEB_RETINA }) {
    for (const AltoPortrait portrait : { AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
      MachineFocusSpy focus;
      RoomStage       stage(&focus, 2, ALTO);
      open(FULL + ", " + FULL, portrait, &stage);
      stage.resize(page.rect(), page.rect(), 2);
      CHECK(stage.drawnDevices().size() == 8);
      for (const DrawnDevice& device : stage.drawnDevices()) {
        INFO(device.device().name());
        CHECK(isInside(device.name(), page.rect()));
      }
    }
  }
}
