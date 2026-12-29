#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "fakes/SameScreens.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/DrawingColors.hpp"
#include "room/RoomStage.hpp"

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

TEST_CASE("RoomStage hides part of a Dover behind its Alto on a page with no width to spare, and takes it out until it is whole as the page gets wider") {
  for (const AltoPortrait portrait : DRAWN) {
    double before = -1e9;
    for (const double width : { 900.0, 1100.0, 1300.0, 1500.0, 2600.0 }) {
      MachineFocusSpy focus;
      RoomStage       stage(&focus, 1, ALTO);
      open(AltoPage(PageRect(0, 0, width, 700), ALTO, 2), { DOVER }, portrait, &stage);
      const PageRect body  = stage.placement().framesOf(0).body();
      const PageRect dover = doversOf(stage)[0];
      CHECK(dover.maxX() - body.maxX() >= before - ROUNDS);
      before = dover.maxX() - body.maxX();
    }
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 1, ALTO);
    open(AltoPage(PageRect(0, 0, 2600, 700), ALTO, 2), { DOVER }, portrait, &stage);
    CHECK(doversOf(stage)[0].minX() >= stage.placement().framesOf(0).body().maxX());
  }
}

TEST_CASE("RoomStage puts a Dover whole under its Alto where that leaves the Altos as large, as on an upright iPhone") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(IPHONE_PORTRAIT, { DOVER }, AltoPortrait::WITH_KEYBOARD, &stage);
  CHECK(doversOf(stage)[0].minY() > stage.placement().framesOf(0).body().maxY());
}

TEST_CASE("RoomStage paints a Dover before the Altos, so that it is behind, and none of it at the left of the middle of the monitor") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(AltoPage(PageRect(0, 0, 800, 700), ALTO, 2), { DOVER }, AltoPortrait::WITH_KEYBOARD, &stage);
  const std::vector<DrawnBox> boxes = stage.drawing();
  const PageRect              dover = doversOf(stage)[0];
  CHECK(dover.minX() < stage.placement().framesOf(0).monitor().maxX());
  CHECK(isInside(boxes.front().rect(), dover));
  for (const DrawnBox& box : boxes) {
    if (isInside(box.rect(), dover) && box.rect().minX() < stage.placement().framesOf(0).monitor().midX()) {
      CHECK(box.color() != DrawingColors::BLUE);
    }
  }
}

TEST_CASE("RoomStage takes a Dover further out where its Alto has a rack of devices, which would hide it") {
  MachineFocusSpy focus;
  RoomStage       plain(&focus, 1, ALTO);
  RoomStage       full(&focus, 1, ALTO);
  const AltoPage  narrow(PageRect(0, 0, 640, 700), ALTO, 2);
  open(narrow, { DOVER }, AltoPortrait::WITH_KEYBOARD, &plain);
  open(narrow, { FULL }, AltoPortrait::WITH_KEYBOARD, &full);
  const AltoFrames alone  = plain.placement().framesOf(0);
  const AltoFrames racked = full.placement().framesOf(0);
  CHECK(racked.group().width() / racked.body().width() > alone.group().width() / alone.body().width());
}

TEST_CASE("RoomStage ends the cable at the last Alto, not at its Dover") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  open(IPAD_LANDSCAPE, { "", DOVER }, AltoPortrait::WITH_KEYBOARD, &stage);
  CHECK(stage.schematic().cable()[0].maxX() < stage.placement().framesOf(1).group().maxX());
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
