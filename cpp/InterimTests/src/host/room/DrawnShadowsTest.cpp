#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "host/panels/GeometryPrinting.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/DrawnShadows.hpp"
#include "room/RoomStage.hpp"

#include <vector>


static const DrawnBox MONITOR(PageRect(0, 0, 310, 385), 22, 0xefe6cf, 2);
static const DrawnBox BEZEL(PageRect(24, 21, 262, 328), 14, 0x2b2d31, 2);
static const DrawnBox KEY(PageRect(400, 0, 20, 20), 1, 0xfbf9f2, 0.5);

static std::vector<DrawnBox> shadowsIn(const std::vector<DrawnBox>& boxes) {
  std::vector<DrawnBox> shadows;
  for (const DrawnBox& box : boxes) {
    if (box.isAShadow()) {
      shadows.push_back(box);
    }
  }
  return shadows;
}

static std::vector<DrawnBox> drawingOf(const std::string& machine, AltoPortrait portrait) {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  stage.resize(IPAD_LANDSCAPE.rect(), IPAD_LANDSCAPE.rect(), 2);
  stage.wire(RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [" + machine + "]}")));
  stage.showWiring(true);
  stage.drawAltosAs(portrait);
  return stage.drawing();
}

TEST_CASE("DrawnShadows gives a shadow to each whole piece, not to what is inside another, nor to a key") {
  const std::vector<DrawnBox> shadows = DrawnShadows::of({ MONITOR, BEZEL, KEY }, 1);
  REQUIRE(shadows.size() == 1);
  CHECK(shadows[0].isAShadow());
  CHECK(shadows[0].rect() == MONITOR.rect());
  CHECK(shadows[0].corner() == MONITOR.corner());
  CHECK(shadows[0].edge() == 0);
  CHECK_FALSE(MONITOR.isAShadow());
}

TEST_CASE("DrawnShadows gives no shadow to a shadow") {
  CHECK(DrawnShadows::of(DrawnShadows::of({ MONITOR }, 1), 1).empty());
}

TEST_CASE("BoxShadow falls to the right and down, as soft and as far as the drawing is large") {
  const BoxShadow whole(1);
  const BoxShadow half(0.5);
  CHECK(whole.x() == 5);
  CHECK(whole.y() == 6);
  CHECK(whole.blur() == 7);
  CHECK(half.x() == 2.5);
  CHECK(half.y() == 3);
  CHECK(half.blur() == 3.5);
  CHECK(BoxShadow::OPACITY == 0.55);
}

TEST_CASE("RoomStage paints the shadows of an Alto and its devices before them, and the one of its keyboard over its cabinet too") {
  const std::string alto = "{\"label\": \"One\", \"drive0\": null, \"playsAudioDAC\": true, \"utilityPort\": \"loudspeaker\"}";
  const std::vector<DrawnBox> withKeyboard = drawingOf(alto, AltoPortrait::WITH_KEYBOARD);
  const std::vector<DrawnBox> shadows      = shadowsIn(withKeyboard);
  REQUIRE(shadows.size() == 6);
  for (size_t box = 0; box < withKeyboard.size(); box++) {
    CHECK(withKeyboard[box].isAShadow() == (box < shadows.size()));
  }
  CHECK(shadowsIn(drawingOf(alto, AltoPortrait::WHOLE)).size() == 9);
}

TEST_CASE("RoomStage paints the shadows of a Dover before it, under those of its Alto") {
  const std::vector<DrawnBox> drawing = drawingOf("{\"label\": \"One\", \"drive0\": null, \"printer\": \"dover\"}", AltoPortrait::WITH_KEYBOARD);
  CHECK(shadowsIn(drawing).size() == 10);
}
