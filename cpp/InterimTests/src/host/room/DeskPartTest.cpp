#include "doctest.h"

#include "fakes/MachineFocusSpy.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/AltoDrawing.hpp"
#include "room/DeskPart.hpp"
#include "room/RoomStage.hpp"

#include <vector>


static bool isInside(const PageRect& inner, const PageRect& outer) {
  return inner.minX() >= outer.minX() && inner.minY() >= outer.minY() && inner.maxX() <= outer.maxX() && inner.maxY() <= outer.maxY();
}

static std::vector<DeskPart> deskPartsOn(const AltoPage& page, int machines, AltoPortrait portrait) {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, machines, ALTO);
  stage.resize(page.rect(), page.rect(), 2);
  stage.drawAltosAs(portrait);
  return stage.deskParts();
}

TEST_CASE("DeskPart covers the drawn keyboard and the drawn mouse of an Alto, each with the section of the help about it") {
  const PageRect body(100, 50, 980, 1200);
  const DeskPart keyboard = DeskPart::keyboardIn(body);
  const DeskPart mouse    = DeskPart::mouseIn(body);
  CHECK(keyboard.section() == "keyboard");
  CHECK(keyboard.label() == "How to use the keyboard");
  CHECK(keyboard.button() == AltoDrawing::keyboardIn(body));
  CHECK(mouse.section() == "mouse");
  CHECK(mouse.label() == "How to use the mouse");
  CHECK(mouse.button() == AltoDrawing::mouseIn(body));
}

TEST_CASE("DeskPart gives a small mouse the width of a finger, inside its Alto") {
  const PageRect body(0, 0, 196, 240);
  const PageRect drawn = AltoDrawing::mouseIn(body);
  const PageRect mouse = DeskPart::mouseIn(body).button();
  CHECK(drawn.width() == doctest::Approx(20));
  CHECK(mouse.width() == doctest::Approx(44));
  CHECK(isInside(drawn, mouse));
  CHECK(isInside(mouse, body));
}

TEST_CASE("RoomStage gives the keyboard and the mouse of each drawn Alto, the keyboard over the mouse, and none where only the screens are shown") {
  CHECK(deskPartsOn(IPAD_LANDSCAPE, 2, AltoPortrait::SCREEN).empty());
  for (AltoPortrait portrait : { AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    const std::vector<DeskPart> parts = deskPartsOn(IPAD_LANDSCAPE, 2, portrait);
    REQUIRE(parts.size() == 4);
    CHECK(parts[0].section() == "mouse");
    CHECK(parts[1].section() == "keyboard");
    CHECK(parts[3].button().minX() > parts[1].button().maxX());
  }
}

TEST_CASE("RoomStage has a place for a finger on the mouse of the only Alto of an iPhone") {
  const std::vector<DeskPart> parts = deskPartsOn(IPHONE_PORTRAIT, 1, AltoPortrait::WITH_KEYBOARD);
  REQUIRE(parts.size() == 2);
  CHECK(parts[0].button().width() >= 44);
}

TEST_CASE("RoomStage has no desk while an Alto is alone") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  stage.resize(IPAD_LANDSCAPE.rect(), IPAD_LANDSCAPE.rect(), 2);
  stage.drawAltosAs(AltoPortrait::WHOLE);
  while (stage.spread(PagePoint(600, 400))) {
  }
  CHECK(stage.stop() == RoomStop::ALONE);
  CHECK(stage.deskParts().empty());
}
