#include "doctest.h"

#include "RoomJSON.hpp"
#include "RunJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/AltoDevices.hpp"
#include "room/DeviceDrawing.hpp"
#include "room/PackLabel.hpp"
#include "room/RoomStage.hpp"

#include <string>
#include <vector>


static const double      ROUNDS = 1e-6;
static const std::string SERVER = "{\"label\": \"Server\", \"drive0\": \"disks/diablo/one.dsk\", \"drive1\": \"disks/diablo/two.dsk44\", \"trident0\": \"disks/trident/ivy.dsk300\", \"trident1\": \"blank T-80\", \"playsAudioDAC\": true}";

static bool isInside(const PageRect& inner, const PageRect& outer) {
  return inner.minX() >= outer.minX() - ROUNDS && inner.minY() >= outer.minY() - ROUNDS && inner.maxX() <= outer.maxX() + ROUNDS && inner.maxY() <= outer.maxY() + ROUNDS;
}

static void open(const std::string& machines, AltoPortrait portrait, const AltoPage& page, RoomStage* stage) {
  stage->resize(page.rect(), page.rect(), 2);
  stage->wire(RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [" + machines + "]}")));
  stage->drawAltosAs(portrait);
}

static std::string packsShownBy(const RoomStage& stage) {
  std::string packs;
  for (const DrawnDevice& device : stage.drawnDevices()) {
    if (device.pack().isShown()) {
      packs += device.pack().text() + ".";
    }
  }
  return packs;
}

TEST_CASE("AltoDevices tells the pack in each drive by the name of its file, with no folder nor extension") {
  const std::vector<AltoDevice> devices = AltoDevices::of(RunJSON::read("some.json", SERVER));
  REQUIRE(devices.size() == 5);
  CHECK(devices[0].pack() == "");
  CHECK(devices[1].pack() == "one");
  CHECK(devices[2].pack() == "two");
  CHECK(devices[3].pack() == "ivy");
  CHECK(devices[4].pack() == "blank T-80");
}

TEST_CASE("PackLabel is in the middle of the glass, as large as the glass leaves it up to its own size, and inside it") {
  const PageRect  glass(100, 50, 200, 40);
  const PackLabel label = PackLabel::on(glass, "games");
  CHECK(label.isShown());
  CHECK(label.text() == "games");
  CHECK(label.place().midX() == doctest::Approx(glass.midX()));
  CHECK(label.place().midY() == doctest::Approx(glass.midY()));
  CHECK(isInside(label.place(), glass));
  const PackLabel small = PackLabel::on(PageRect(100, 50, 200, 12), "games");
  CHECK(small.isShown());
  CHECK(small.letterSize() < label.letterSize());
  CHECK(isInside(small.place(), PageRect(100, 50, 200, 12)));
}

TEST_CASE("PackLabel is not shown where its letters would be too small to read, nor with no pack") {
  CHECK_FALSE(PackLabel::on(PageRect(0, 0, 200, 9), "games").isShown());
  CHECK_FALSE(PackLabel::on(PageRect(0, 0, 30, 40), "games").isShown());
  CHECK_FALSE(PackLabel::on(PageRect(0, 0, 200, 40), "").isShown());
  CHECK_FALSE(PackLabel::none().isShown());
}

TEST_CASE("RoomStage puts the label of each pack on the glass of its drive, off the drive's name, in the drives it draws") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(SERVER, AltoPortrait::WHOLE, WEB_RETINA, &stage);
  CHECK(packsShownBy(stage) == "blank T-80.ivy.one.two.");
  for (const DrawnDevice& device : stage.drawnDevices()) {
    if (device.pack().isShown()) {
      CHECK(isInside(device.pack().place(), DeviceDrawing::of(device.device().kind()).glassIn(device.frame())));
      CHECK_FALSE(device.pack().place().meets(device.name()));
    }
  }
}

TEST_CASE("RoomStage shows no pack of a first drive that the desk hides") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open("{\"label\": \"1\", \"drive0\": \"disks/diablo/one.dsk\"}", AltoPortrait::WITH_KEYBOARD, WEB_RETINA, &stage);
  CHECK(packsShownBy(stage).empty());
}

TEST_CASE("RoomStage leaves the name of a drive in its middle where the name of its pack does not fit, and puts it at the right of the one that does") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  open("{\"label\": \"1\", \"drive0\": \"disks/diablo/a-very-long-name-of-a-pack.dsk\"}, {\"label\": \"2\", \"drive0\": \"disks/diablo/one.dsk\"}", AltoPortrait::WHOLE, IPHONE_PORTRAIT, &stage);
  const std::vector<DrawnDevice> drives = stage.drawnDevices();
  REQUIRE(drives.size() == 2);
  CHECK(packsShownBy(stage) == "one.");
  CHECK(drives[0].name().midX() == doctest::Approx(drives[0].frame().midX()));
  CHECK(drives[1].name().minX() > drives[1].pack().place().maxX());
  CHECK(isInside(drives[1].name(), drives[1].frame()));
}

TEST_CASE("DeviceDrawing has the glass of each drive inside it, and none in what is no drive") {
  const PageRect frame(10, 20, 474, 500);
  for (DeviceKind kind : { DeviceKind::FIRST_DIABLO, DeviceKind::SECOND_DIABLO, DeviceKind::TRIDENT_T80, DeviceKind::TRIDENT_T300 }) {
    const DeviceDrawing drawing = DeviceDrawing::of(kind);
    const PageRect      whole(PagePoint(10, 20), drawing.size());
    CHECK(drawing.glassIn(whole).width() > 0);
    CHECK(isInside(drawing.glassIn(whole), whole));
  }
  CHECK(DeviceDrawing::of(DeviceKind::DOVER).glassIn(frame).width() == 0);
}
