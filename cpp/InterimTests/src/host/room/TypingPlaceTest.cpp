#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/RoomStage.hpp"
#include "room/TypingPlace.hpp"

#include <string>


static const PageRect HYTYPE     = PageRect(100, 500, 597, 302);
static const double   FIRST_LINE = 1.0 / 11;

TEST_CASE("TypingPlace has the paper where the HyType at rest has it, its first line just over the roller") {
  const TypingPlace place(2, HYTYPE, 0);
  CHECK(place.machine() == 2);
  CHECK(place.sheet().minX() == doctest::Approx(250));
  CHECK(place.sheet().width() == doctest::Approx(300));
  CHECK(place.sheet().minY() - FIRST_LINE * place.inked().height() == doctest::Approx(HYTYPE.minY()).epsilon(0.01));
  CHECK(place.sheet().maxY() == doctest::Approx(place.inked().maxY()));
  CHECK(place.opening().maxY() > place.inked().minY());
}

TEST_CASE("TypingPlace lets the paper rise over the HyType, but not over the device above it") {
  CHECK(TypingPlace(0, HYTYPE, 0).opening().minY() == doctest::Approx(240));
  const PageRect low = TypingPlace(0, HYTYPE, 480).opening();
  CHECK(low.minY() == doctest::Approx(480));
  CHECK(low.maxY() == doctest::Approx(TypingPlace(0, HYTYPE, 0).opening().maxY()));
}

TEST_CASE("TypingPlace keeps the carriage in its slot from one side of the paper to the other") {
  const TypingPlace place(0, HYTYPE, 0);
  CHECK(place.carriage().midX() == doctest::Approx(place.sheet().minX()));
  CHECK(place.carriage().midX() + place.travel() == doctest::Approx(place.sheet().maxX()));
  CHECK(place.carriage().minX() > place.slot().minX());
  CHECK(place.carriage().maxX() + place.travel() < place.slot().maxX());
}

TEST_CASE("RoomStage gives the place where each drawn HyType types, and none where it is an icon") {
  const std::string gypsy = "{\"label\": \"Gypsy\", \"drive0\": null, \"utilityPort\": \"hytype\"}";
  MachineFocusSpy   focus;
  RoomStage         stage(&focus, 2, ALTO);
  stage.resize(IPAD_LANDSCAPE.rect(), IPAD_LANDSCAPE.rect(), 2);
  stage.wire(RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"Plain\", \"drive0\": null}, " + gypsy + "]}")));
  stage.showWiring(true);
  CHECK(stage.typingPlaces().empty());
  stage.drawAltosAs(AltoPortrait::WHOLE);
  CHECK(stage.typingPlaces().size() == 1);
  CHECK(stage.typingPlaces()[0].machine() == 1);
  CHECK(stage.typingPlaces()[0].slot().width() < stage.drawnDevices()[0].frame().width());
}
