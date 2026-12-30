#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "fakes/SameScreens.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/DeviceDrawing.hpp"
#include "room/DrawingColors.hpp"
#include "room/RoomStage.hpp"

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>


static const double                    ROUNDS = 0.51;
static const std::vector<AltoPage>     PAGES  = { IPAD_LANDSCAPE, IPAD_PORTRAIT, IPAD_MINI_PORTRAIT, IPHONE_LANDSCAPE, IPHONE_PORTRAIT, WEB_RETINA };
static const std::vector<AltoPortrait> DRAWN  = { AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE };
static const std::string               DOVER  = ", \"printer\": \"dover\"";
static const std::string               FULL   = DOVER + ", \"drive1\": \"blank\", \"trident0\": \"blank T-80\", \"playsAudioDAC\": true, \"utilityPort\": \"loudspeaker\"";

static std::string alto(int host, const std::string& hardware) {
  return "{\"label\": \"Alto\", \"drive0\": null, \"hostAddress\": \"" + std::to_string(host) + "\"" + hardware + "}";
}

static void open(const AltoPage& page, const std::vector<std::string>& hardware, AltoPortrait portrait, RoomStage* stage) {
  std::string machines;
  for (size_t machine = 0; machine < hardware.size(); machine++) {
    machines += (machine == 0 ? "" : ", ") + alto((int) machine + 1, hardware[machine]);
  }
  stage->resize(page.rect(), page.rect(), 2);
  stage->wire(RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [" + machines + "]}")));
  stage->showWiring(true);
  stage->drawAltosAs(portrait);
}

static std::vector<PageRect> doversOf(const RoomStage& stage) {
  std::vector<PageRect> dovers;
  for (const DrawnDevice& device : stage.drawnDevices()) {
    if (device.device().kind() == DeviceKind::DOVER) {
      dovers.push_back(device.frame());
    }
  }
  return dovers;
}

static bool isInside(const PageRect& rect, const PageRect& page) {
  return rect.minX() >= page.minX() - ROUNDS && rect.minY() >= page.minY() - ROUNDS && rect.maxX() <= page.maxX() + ROUNDS && rect.maxY() <= page.maxY() + ROUNDS;
}

TEST_CASE("RoomStage draws the Dover of a drawn Alto, not its icon, in the group of its Alto, inside the page and off every other Alto") {
  for (const AltoPage& page : PAGES) {
    for (const AltoPortrait portrait : DRAWN) {
      for (const std::vector<std::string>& hardware : std::vector<std::vector<std::string>>({ { DOVER }, { FULL }, { "", DOVER }, { FULL, "" }, { "", "", DOVER }, { "", FULL, "", "" }, { DOVER, DOVER } })) {
        MachineFocusSpy focus;
        RoomStage       stage(&focus, (int) hardware.size(), ALTO);
        stage.showPanelButton(true);
        open(page, hardware, portrait, &stage);
        const ScreenPlacement       placement = stage.placement();
        const std::vector<PageRect> dovers    = doversOf(stage);
        size_t                      dover     = 0;
        CHECK(stage.schematic().devices().empty());
        for (int machine = 0; machine < (int) hardware.size(); machine++) {
          const PageRect group = placement.framesOf(machine).group();
          CHECK(isInside(group, page.rect()));
          CHECK_FALSE(group.meets(stage.panelButton()));
          for (int other = 0; other < machine; other++) {
            CHECK_FALSE(group.meets(placement.framesOf(other).group()));
          }
          if (hardware[(size_t) machine].empty()) {
            CHECK(group == placement.framesOf(machine).body());
            continue;
          }
          REQUIRE(dover < dovers.size());
          CHECK(isInside(dovers[dover], group));
          dover++;
        }
        CHECK(dover == dovers.size());
        for (const DrawnBox& box : stage.drawing()) {
          CHECK(isInside(box.rect(), page.rect()));
        }
      }
    }
  }
}

TEST_CASE("RoomStage hides part of a Dover behind its Alto on a page with no width to spare, and takes it out by the left until it is whole as the page gets wider") {
  for (const AltoPortrait portrait : DRAWN) {
    double before = -1e9;
    for (const double width : { 900.0, 1100.0, 1300.0, 1500.0, 2600.0 }) {
      MachineFocusSpy focus;
      RoomStage       stage(&focus, 1, ALTO);
      open(AltoPage(PageRect(0, 0, width, 700), ALTO, 2), { DOVER }, portrait, &stage);
      const PageRect body  = stage.placement().framesOf(0).body();
      const PageRect dover = doversOf(stage)[0];
      CHECK(dover.minX() < body.minX());
      CHECK(body.minX() - dover.minX() >= before - ROUNDS);
      before = body.minX() - dover.minX();
    }
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 1, ALTO);
    open(AltoPage(PageRect(0, 0, 2600, 700), ALTO, 2), { DOVER }, portrait, &stage);
    CHECK(doversOf(stage)[0].maxX() <= stage.placement().framesOf(0).body().minX());
  }
}

TEST_CASE("RoomStage always shows the box where the sheets of a Dover come out, whole and off its Alto") {
  for (const AltoPage& page : PAGES) {
    for (const AltoPortrait portrait : DRAWN) {
      for (const std::vector<std::string>& hardware : std::vector<std::vector<std::string>>({ { DOVER }, { FULL }, { "", DOVER }, { "", "", FULL, "" } })) {
        MachineFocusSpy focus;
        RoomStage       stage(&focus, (int) hardware.size(), ALTO);
        open(page, hardware, portrait, &stage);
        const int        machine = hardware.size() == 1 ? 0 : hardware.size() == 2 ? 1 : 2;
        const AltoFrames alto    = stage.placement().framesOf(machine);
        const PageRect   dover   = doversOf(stage)[0];
        const double     scale   = dover.height() / 1054;
        const PageRect   box(dover.minX(), dover.minY() + 130 * scale, 260 * scale, 470 * scale);
        CHECK_FALSE(box.meets(alto.body()));
      }
    }
  }
}

TEST_CASE("RoomStage writes the name of a Dover in the middle of the part of it that shows, not at its left end") {
  for (const AltoPortrait portrait : DRAWN) {
    for (const double width : { 900.0, 1100.0, 1300.0, 1500.0, 2600.0 }) {
      MachineFocusSpy focus;
      RoomStage       stage(&focus, 1, ALTO);
      open(AltoPage(PageRect(0, 0, width, 700), ALTO, 2), { DOVER }, portrait, &stage);
      const PageRect name  = stage.drawnDevices()[0].name();
      const PageRect dover = doversOf(stage)[0];
      const double   shown = std::min(dover.maxX(), stage.placement().framesOf(0).body().minX()) - dover.minX();
      CHECK(name.midX() - dover.minX() == doctest::Approx(shown / 2).epsilon(0.03));
    }
  }
}

TEST_CASE("DeviceDrawing gives the Dover a box for its sheets high at the left and one for the blank paper low at the right, and a green light when it is ready") {
  const PageRect              whole(0, 0, 1987, 1054);
  const std::vector<DrawnBox> boxes   = DeviceDrawing::of(DeviceKind::DOVER).boxesIn(whole);
  bool                        hasLeft = false, hasRight = false, isReady = false;
  for (const DrawnBox& box : boxes) {
    CHECK(isInside(box.rect(), whole));
    hasLeft  = hasLeft || box.rect() == PageRect(0, 130, 260, 470);
    hasRight = hasRight || box.rect() == PageRect(1660, 440, 327, 614);
    isReady  = isReady || box.color() == DrawingColors::GREEN;
  }
  CHECK(hasLeft);
  CHECK(hasRight);
  CHECK(isReady);
}

TEST_CASE("RoomStage puts a Dover whole under its Alto where that leaves the Altos as large, as on an upright iPhone") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(IPHONE_PORTRAIT, { DOVER }, AltoPortrait::WITH_KEYBOARD, &stage);
  CHECK(doversOf(stage)[0].minY() > stage.placement().framesOf(0).body().maxY());
}

TEST_CASE("RoomStage paints a Dover before the Altos, so that it is behind, and none of it at the right of the middle of the monitor") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(AltoPage(PageRect(0, 0, 800, 700), ALTO, 2), { DOVER }, AltoPortrait::WITH_KEYBOARD, &stage);
  const std::vector<DrawnBox> boxes = stage.drawing();
  const PageRect              dover = doversOf(stage)[0];
  CHECK(dover.maxX() > stage.placement().framesOf(0).monitor().minX());
  CHECK(isInside(boxes.front().rect(), dover));
  for (const DrawnBox& box : boxes) {
    if (isInside(box.rect(), dover) && box.rect().maxX() > stage.placement().framesOf(0).monitor().midX() + ROUNDS) {
      CHECK(box.color() != DrawingColors::BLUE);
    }
  }
}

TEST_CASE("RoomStage shows as much of a Dover with a rack of devices at the other side of its Alto as without it") {
  MachineFocusSpy focus;
  RoomStage       plain(&focus, 1, ALTO);
  RoomStage       full(&focus, 1, ALTO);
  const AltoPage  narrow(PageRect(0, 0, 640, 700), ALTO, 2);
  open(narrow, { DOVER }, AltoPortrait::WITH_KEYBOARD, &plain);
  open(narrow, { FULL }, AltoPortrait::WITH_KEYBOARD, &full);
  CHECK(full.placement() == plain.placement());
}

TEST_CASE("RoomStage starts the cable at the first Alto, not at its Dover") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  open(AltoPage(PageRect(0, 0, 2600, 834), ALTO, 2), { DOVER, "" }, AltoPortrait::WITH_KEYBOARD, &stage);
  CHECK(stage.schematic().cable()[0].minX() > doversOf(stage)[0].minX());
}

TEST_CASE("RoomStage lets a Dover go with the switch of the devices, and the Altos are as large as without it") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  RoomStage       plain(&focus, 2, ALTO);
  open(IPAD_LANDSCAPE, { "", DOVER }, AltoPortrait::WHOLE, &stage);
  open(IPAD_LANDSCAPE, { "", "" }, AltoPortrait::WHOLE, &plain);
  stage.showWiring(false);
  plain.showWiring(false);
  CHECK(stage.placement() == plain.placement());
  CHECK(doversOf(stage).empty());
}

TEST_CASE("RoomStage keeps the Altos in columns with a Dover at the left of one of them") {
  for (const AltoPage& page : { IPAD_PORTRAIT, IPHONE_PORTRAIT }) {
    for (const AltoPortrait portrait : DRAWN) {
      for (const std::vector<std::string>& hardware : std::vector<std::vector<std::string>>({ { DOVER, "", "", "" }, { "", DOVER, "", "" }, { "", "", "", DOVER } })) {
        MachineFocusSpy focus;
        RoomStage       stage(&focus, 4, ALTO);
        open(page, hardware, portrait, &stage);
        const ScreenPlacement placement = stage.placement();
        for (int machine = 1; machine < 4; machine++) {
          for (int other = 0; other < machine; other++) {
            const PageRect one = placement.framesOf(machine).body();
            const PageRect two = placement.framesOf(other).body();
            CHECK((std::abs(one.minX() - two.minX()) < 1.1 || std::abs(one.minX() - two.minX()) > one.width() - 1));
          }
        }
      }
    }
  }
}
