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

TEST_CASE("DrawnShadows gives no second shadow to a piece painted right after its own") {
  CHECK(DrawnShadows::of({ DrawnBox::shadowOf(MONITOR.rect(), MONITOR.corner(), BoxShadow(1)), MONITOR, BEZEL }, 1).empty());
}

TEST_CASE("RoomStage paints first the shadows of the cabinet of an Alto and of its devices, and the one of what stands on the cabinet over it, before its piece") {
  const std::string alto = "{\"label\": \"One\", \"drive0\": null, \"playsAudioDAC\": true, \"utilityPort\": \"loudspeaker\"}";
  for (const AltoPortrait portrait : { AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    const std::vector<DrawnBox> drawing = drawingOf(alto, portrait);
    std::vector<double>         standing;
    size_t                      first = 0;
    while (drawing[first].isAShadow()) {
      first++;
    }
    CHECK(first == (portrait == AltoPortrait::WHOLE ? 4 : 3));
    for (size_t box = first; box < drawing.size(); box++) {
      if (drawing[box].isAShadow()) {
        REQUIRE(box + 1 < drawing.size());
        CHECK(drawing[box + 1].rect() == drawing[box].rect());
        standing.push_back(drawing[box].rect().width() / drawing[first].rect().width() * 490);
      }
    }
    REQUIRE(standing.size() == 4);
    CHECK(standing[0] == doctest::Approx(470));
    CHECK(standing[1] == doctest::Approx(440));
    CHECK(standing[2] == doctest::Approx(50));
    CHECK(standing[3] == doctest::Approx(310));
  }
}

TEST_CASE("RoomStage paints the shadows of a Dover before it, under those of its Alto") {
  const std::vector<DrawnBox> drawing = drawingOf("{\"label\": \"One\", \"drive0\": null, \"printer\": \"dover\"}", AltoPortrait::WITH_KEYBOARD);
  CHECK(shadowsIn(drawing).size() == 11);
}
