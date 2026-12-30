#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/RoomStage.hpp"

#include <optional>
#include <string>
#include <vector>


static const double                ROUNDS  = 0.51;
static const std::vector<AltoPage> PAGES   = { IPAD_LANDSCAPE, IPAD_PORTRAIT, IPAD_MINI_PORTRAIT, IPHONE_LANDSCAPE, IPHONE_PORTRAIT, WEB_RETINA };
static const std::string           T300    = ", \"trident0\": \"blank T-300\"";
static const std::string           T80     = ", \"trident0\": \"blank T-80\"";
static const std::string           DOVER   = ", \"printer\": \"dover\"";
static const std::string           SOUNDS  = ", \"playsAudioDAC\": true, \"utilityPort\": \"loudspeaker\"";
static const std::string           DRIVE_1 = ", \"drive1\": \"blank\"";

static void open(const AltoPage& page, const std::vector<std::string>& hardware, AltoPortrait portrait, RoomStage* stage) {
  std::string machines;
  for (size_t machine = 0; machine < hardware.size(); machine++) {
    machines += std::string(machine == 0 ? "" : ", ") + "{\"label\": \"Alto\", \"drive0\": null, \"hostAddress\": \"" + std::to_string(machine + 1) + "\"" + hardware[machine] + "}";
  }
  stage->showPanelButton(true);
  stage->resize(page.rect(), page.rect(), 2);
  stage->wire(RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [" + machines + "]}")));
  stage->showWiring(true);
  stage->drawAltosAs(portrait);
}

static std::optional<DrawnDevice> drawn(DeviceKind kind, const RoomStage& stage) {
  for (const DrawnDevice& device : stage.drawnDevices()) {
    if (device.device().kind() == kind) {
      return device;
    }
  }
  return {};
}

static bool isInside(const PageRect& rect, const PageRect& page) {
  return rect.minX() >= page.minX() - ROUNDS && rect.minY() >= page.minY() - ROUNDS && rect.maxX() <= page.maxX() + ROUNDS && rect.maxY() <= page.maxY() + ROUNDS;
}

static const std::vector<std::vector<std::string>> ROOMS = { { T300 }, { T300 + DOVER }, { T300 + SOUNDS + DRIVE_1 }, { "", T300 }, { "", T300 + DOVER }, { "", T300, "", "" }, { T300, T300, T300 } };

TEST_CASE("RoomStage stands a Trident T-300 on the floor at the right of the cabinet of its whole Alto, inside its group and the page") {
  for (const AltoPage& page : PAGES) {
    for (const std::vector<std::string>& hardware : ROOMS) {
      MachineFocusSpy focus;
      RoomStage       stage(&focus, (int) hardware.size(), ALTO);
      open(page, hardware, AltoPortrait::WHOLE, &stage);
      const int                        machine = hardware.size() == 1 || hardware.size() == 3 ? 0 : 1;
      const AltoFrames                 alto    = stage.placement().framesOf(machine);
      const std::optional<DrawnDevice> trident = drawn(DeviceKind::TRIDENT_T300, stage);
      REQUIRE(trident.has_value());
      CHECK(trident->frame().maxY() == doctest::Approx(alto.body().maxY()));
      CHECK(trident->frame().minX() >= alto.base().maxX() - ROUNDS);
      CHECK(trident->frame().width() >= 74 * alto.monitor().width() / 310 - ROUNDS);
      CHECK(isInside(trident->frame(), alto.group()));
      CHECK(isInside(trident->name(), page.rect()));
      for (int other = 0; other < (int) hardware.size(); other++) {
        CHECK((other == machine || !stage.placement().framesOf(other).body().meets(trident->frame())));
        CHECK((other == machine || !trident->hasName() || !stage.placement().framesOf(other).body().meets(trident->name())));
      }
      for (const DrawnBox& box : stage.drawing()) {
        CHECK(isInside(box.rect(), page.rect()));
      }
    }
  }
}

TEST_CASE("RoomStage gives a Trident T-300 on the floor no more of the width of its whole Alto than the part that shows beside the cabinet") {
  for (const AltoPage& page : PAGES) {
    for (const std::vector<std::string>& hardware : ROOMS) {
      std::vector<std::string> smaller = hardware;
      for (std::string& machine : smaller) {
        const size_t trident = machine.find(T300);
        if (trident != std::string::npos) {
          machine.replace(trident, T300.size(), T80);
        }
      }
      MachineFocusSpy focus;
      RoomStage       floor(&focus, (int) hardware.size(), ALTO);
      RoomStage       rack(&focus, (int) hardware.size(), ALTO);
      open(page, hardware, AltoPortrait::WHOLE, &floor);
      open(page, smaller, AltoPortrait::WHOLE, &rack);
      CHECK(floor.placement().zoom() >= rack.placement().zoom() * 490 / 564 - 1e-6);
    }
  }
}

TEST_CASE("RoomStage takes a Trident T-300 out from behind the cabinet, until it is whole, where the page has width to spare") {
  for (const std::vector<std::string>& hardware : std::vector<std::vector<std::string>>({ { T300 }, { "", T300 } })) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, (int) hardware.size(), ALTO);
    open(AltoPage(PageRect(0, 0, 2600, 700), ALTO, 2), hardware, AltoPortrait::WHOLE, &stage);
    const AltoFrames alto = stage.placement().framesOf((int) hardware.size() - 1);
    CHECK(drawn(DeviceKind::TRIDENT_T300, stage)->frame().width() == doctest::Approx(140 * alto.monitor().width() / 310));
    CHECK(drawn(DeviceKind::TRIDENT_T300, stage)->frame().minX() > alto.base().maxX());
  }
}

TEST_CASE("RoomStage names the Trident T-300 of one of four whole Altos in a row on an iPad, and none where the name would hide the cabinet") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 4, ALTO);
  open(IPAD_LANDSCAPE, { "", T300, "", "" }, AltoPortrait::WHOLE, &stage);
  REQUIRE(stage.placement().framesOf(0).body().minY() == stage.placement().framesOf(3).body().minY());
  CHECK(drawn(DeviceKind::TRIDENT_T300, stage)->hasName());
  open(IPHONE_LANDSCAPE, { "", T300, "", "" }, AltoPortrait::WHOLE, &stage);
  CHECK_FALSE(drawn(DeviceKind::TRIDENT_T300, stage)->hasName());
}

TEST_CASE("RoomStage keeps a Trident T-300 beside the monitor where the cabinet is not drawn") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(IPAD_LANDSCAPE, { T300 }, AltoPortrait::WITH_KEYBOARD, &stage);
  CHECK(drawn(DeviceKind::TRIDENT_T300, stage)->frame().maxY() <= stage.placement().framesOf(0).base().minY() + ROUNDS);
}

TEST_CASE("RoomStage keeps the whole Altos of rows as long as each other in columns, whichever of them has a Trident T-300 beside it") {
  for (const AltoPage& page : PAGES) {
    for (const std::vector<std::string>& hardware : std::vector<std::vector<std::string>>({ { "", T300, "", "" }, { T300, "", "", "" }, { "", "", T300, "" }, { "", T300 }, { T300, "", "", "", "", "" } })) {
      MachineFocusSpy focus;
      RoomStage       stage(&focus, (int) hardware.size(), ALTO);
      open(page, hardware, AltoPortrait::WHOLE, &stage);
      std::vector<std::vector<double>> rows;
      double                           top = -1;
      for (int machine = 0; machine < (int) hardware.size(); machine++) {
        const PageRect body = stage.placement().framesOf(machine).body();
        if (body.minY() > top + ROUNDS) {
          rows.push_back({});
          top = body.minY();
        }
        rows.back().push_back(body.minX());
      }
      for (const std::vector<double>& row : rows) {
        if (row.size() == rows.front().size()) {
          for (size_t column = 0; column < row.size(); column++) {
            CHECK(row[column] == doctest::Approx(rows.front()[column]).epsilon(0.002));
          }
        }
      }
    }
  }
}
