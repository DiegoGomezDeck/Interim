#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/AltoDrawing.hpp"
#include "room/HelpPlace.hpp"
#include "room/RoomStage.hpp"

#include <algorithm>
#include <string>
#include <vector>


static const std::string DEVICES    = ", \"playsAudioDAC\": true, \"utilityPort\": \"loudspeaker\", \"printer\": \"dover\", \"drive1\": \"blank\", \"trident0\": \"blank T-80\", \"trident1\": \"blank T-300\"";
static const std::string HYTYPE     = ", \"utilityPort\": \"hytype\"";
static const std::string FIRST_ALTO = "{\"label\": \"1\", \"drive0\": null, \"hostAddress\": \"1\"";

static bool isInside(const PageRect& inner, const PageRect& outer) {
  return inner.minX() >= outer.minX() && inner.minY() >= outer.minY() && inner.maxX() <= outer.maxX() && inner.maxY() <= outer.maxY();
}

static std::vector<HelpPlace> helpPlacesOn(const AltoPage& page, int machines, AltoPortrait portrait) {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, machines, ALTO);
  stage.resize(page.rect(), page.rect(), 2);
  stage.drawAltosAs(portrait);
  return stage.helpPlaces();
}

static std::vector<std::string> labelsOf(const std::vector<HelpPlace>& places) {
  std::vector<std::string> labels;
  for (const HelpPlace& place : places) {
    labels.push_back(place.label());
  }
  std::sort(labels.begin(), labels.end());
  return labels;
}

static std::vector<PageRect> buttonsOf(const std::string& section, const std::vector<HelpPlace>& places) {
  std::vector<PageRect> buttons;
  for (const HelpPlace& place : places) {
    if (place.section() == section) {
      buttons.push_back(place.button());
    }
  }
  return buttons;
}

static void wire(const std::string& hardware, AltoPortrait portrait, const AltoPage& page, RoomStage* stage) {
  stage->resize(page.rect(), page.rect(), 2);
  stage->wire(RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [" + FIRST_ALTO + hardware + "}, {\"label\": \"2\", \"drive0\": null, \"hostAddress\": \"2\"}]}")));
  stage->showWiring(true);
  stage->drawAltosAs(portrait);
}

TEST_CASE("HelpPlace covers the drawn keyboard and the drawn mouse of an Alto, each with the section of the help about it") {
  const PageRect body(100, 50, 980, 1200);
  const HelpPlace keyboard = HelpPlace::keyboardIn(body);
  const HelpPlace mouse    = HelpPlace::mouseIn(body);
  CHECK(keyboard.section() == "keyboard");
  CHECK(keyboard.label() == "How to use the keyboard");
  CHECK(keyboard.button() == AltoDrawing::keyboardIn(body));
  CHECK(mouse.section() == "mouse");
  CHECK(mouse.label() == "How to use the mouse");
  CHECK(mouse.button() == AltoDrawing::mouseIn(body));
}

TEST_CASE("HelpPlace gives a small mouse the width of a finger, inside its Alto") {
  const PageRect body(0, 0, 196, 240);
  const PageRect drawn = AltoDrawing::mouseIn(body);
  const PageRect mouse = HelpPlace::mouseIn(body).button();
  CHECK(drawn.width() == doctest::Approx(20));
  CHECK(mouse.width() == doctest::Approx(44));
  CHECK(isInside(drawn, mouse));
  CHECK(isInside(mouse, body));
}

TEST_CASE("RoomStage gives the keyboard and the mouse of each drawn Alto, the keyboard over the mouse, and none where only the screens are shown") {
  CHECK(helpPlacesOn(IPAD_LANDSCAPE, 2, AltoPortrait::SCREEN).empty());
  for (AltoPortrait portrait : { AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    const std::vector<HelpPlace> places = helpPlacesOn(IPAD_LANDSCAPE, 2, portrait);
    REQUIRE(places.size() >= 4);
    const std::vector<PageRect> mice      = buttonsOf("mouse", places);
    const std::vector<PageRect> keyboards = buttonsOf("keyboard", places);
    REQUIRE(mice.size() == 2);
    REQUIRE(keyboards.size() == 2);
    CHECK(keyboards[1].minX() > keyboards[0].maxX());
    CHECK(places.back().section() == "keyboard");
  }
}

TEST_CASE("RoomStage has a place for a finger on the mouse of the only Alto of an iPhone") {
  const std::vector<HelpPlace> places = helpPlacesOn(IPHONE_PORTRAIT, 1, AltoPortrait::WITH_KEYBOARD);
  REQUIRE(places.size() == 2);
  CHECK(places[0].button().width() >= 44);
}

TEST_CASE("RoomStage has no desk while an Alto is alone") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  stage.resize(IPAD_LANDSCAPE.rect(), IPAD_LANDSCAPE.rect(), 2);
  stage.drawAltosAs(AltoPortrait::WHOLE);
  while (stage.spread(PagePoint(600, 400))) {
  }
  CHECK(stage.stop() == RoomStop::ALONE);
  CHECK(stage.helpPlaces().empty());
}

TEST_CASE("HelpPlace gives each kind of device the section of the help about it, and says its name") {
  const PageRect frame(10, 20, 50, 60);
  const auto     placeOf = [&frame](DeviceKind kind, const std::string& name) { return HelpPlace::deviceAt(AltoDevice(kind, name), 3, frame); };
  CHECK(placeOf(DeviceKind::AUDIO_DAC, "Audio DAC").section() == "sound");
  CHECK(placeOf(DeviceKind::LOUDSPEAKER, "Loudspeaker").section() == "sound");
  CHECK(placeOf(DeviceKind::DOVER, "Dover").section() == "printers");
  CHECK(placeOf(DeviceKind::HYTYPE, "HyType").section() == "printers");
  CHECK(placeOf(DeviceKind::SECOND_DIABLO, "Diablo 31").section() == "disks");
  CHECK(placeOf(DeviceKind::TRIDENT_T80, "Trident T-80").section() == "disks");
  CHECK(placeOf(DeviceKind::TRIDENT_T300, "Trident T-300").section() == "disks");
  CHECK(placeOf(DeviceKind::DOVER, "Dover").label() == "About the Dover");
  CHECK(placeOf(DeviceKind::DOVER, "Dover").button() == frame);
}

TEST_CASE("HelpPlace says which Alto a printer prints for, and none for what does not print") {
  const PageRect frame(10, 20, 50, 60);
  CHECK(HelpPlace::deviceAt(AltoDevice(DeviceKind::DOVER, "Dover"), 3, frame).printsFor() == 3);
  CHECK(HelpPlace::deviceAt(AltoDevice(DeviceKind::HYTYPE, "HyType"), 0, frame).printsFor() == 0);
  CHECK(HelpPlace::deviceAt(AltoDevice(DeviceKind::TRIDENT_T80, "Trident T-80"), 3, frame).printsFor() == HelpPlace::NO_ALTO);
  CHECK(HelpPlace::keyboardIn(frame).printsFor() == HelpPlace::NO_ALTO);
  CHECK(HelpPlace::ethernetAt(frame).printsFor() == HelpPlace::NO_ALTO);
}

TEST_CASE("RoomStage says of each printer, as an icon or as it is drawn, which Alto it prints for") {
  for (AltoPortrait portrait : { AltoPortrait::SCREEN, AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 2, ALTO);
    stage.resize(IPAD_LANDSCAPE.rect(), IPAD_LANDSCAPE.rect(), 2);
    stage.wire(RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [" + FIRST_ALTO + ", \"printer\": \"dover\"}, {\"label\": \"2\", \"drive0\": null, \"hostAddress\": \"2\"" + HYTYPE + "}]}")));
    stage.showWiring(true);
    stage.drawAltosAs(portrait);
    std::vector<int> printsFor;
    for (const HelpPlace& place : stage.helpPlaces()) {
      if (place.section() == "printers") {
        printsFor.push_back(place.printsFor());
      }
    }
    std::sort(printsFor.begin(), printsFor.end());
    CHECK(printsFor == std::vector<int>({ 0, 1 }));
  }
}

TEST_CASE("RoomStage gives a place to the cable and to each device, as an icon by a screen or as it is drawn, and to the first drive where the cabinet shows it") {
  const std::vector<std::string> devices = { "About the Audio DAC", "About the Dover", "About the Ethernet", "About the Loudspeaker", "About the Diablo 31", "About the Trident T-300", "About the Trident T-80" };
  for (const AltoPage& page : { IPAD_LANDSCAPE, IPHONE_PORTRAIT, WEB_RETINA }) {
    for (AltoPortrait portrait : { AltoPortrait::SCREEN, AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
      MachineFocusSpy focus;
      RoomStage       stage(&focus, 2, ALTO);
      wire(DEVICES, portrait, page, &stage);
      std::vector<std::string> labels = devices;
      if (portrait != AltoPortrait::SCREEN) {
        labels.insert(labels.end(), { "How to use the keyboard", "How to use the keyboard", "How to use the mouse", "How to use the mouse" });
      }
      if (portrait == AltoPortrait::WHOLE) {
        labels.insert(labels.end(), { "About the Diablo", "About the Diablo" });
      }
      std::sort(labels.begin(), labels.end());
      CHECK(labelsOf(stage.helpPlaces()) == labels);
    }
  }
}

TEST_CASE("RoomStage gives the first drive with a pack one place, its icon, its light on the desk or its drawing, the desk's as wide as a finger and under the mouse's") {
  for (AltoPortrait portrait : { AltoPortrait::SCREEN, AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 1, ALTO);
    stage.resize(IPHONE_PORTRAIT.rect(), IPHONE_PORTRAIT.rect(), 2);
    stage.wire(RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"1\", \"drive0\": \"disks/diablo/games.dsk\"}]}")));
    stage.drawAltosAs(portrait);
    const std::vector<HelpPlace> places = stage.helpPlaces();
    const std::vector<PageRect>  drives = buttonsOf("disks", places);
    REQUIRE(drives.size() == 1);
    CHECK(places.front().section() == "disks");
    CHECK(places.front().label() == "About the Diablo 31");
    if (portrait == AltoPortrait::WITH_KEYBOARD) {
      CHECK(drives[0].width() >= 44);
      CHECK(isInside(drives[0], stage.placement().framesOf(0).body()));
      CHECK(isInside(stage.drawnDevices()[0].name(), drives[0]));
    }
  }
}

TEST_CASE("RoomStage says the model of the first drive of a whole Alto with its devices hidden too") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  stage.resize(IPAD_LANDSCAPE.rect(), IPAD_LANDSCAPE.rect(), 2);
  stage.wire(RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"1\", \"drive0\": \"disks/diablo/tex.dsk44\"}]}")));
  stage.drawAltosAs(AltoPortrait::WHOLE);
  stage.showWiring(false);
  CHECK(stage.helpPlaces().front().label() == "About the Diablo 44");
}

TEST_CASE("RoomStage gives each drawn device a place with its name in it") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  wire(DEVICES, AltoPortrait::WITH_KEYBOARD, IPHONE_PORTRAIT, &stage);
  const std::vector<PageRect> sounds = buttonsOf("sound", stage.helpPlaces());
  std::vector<DrawnDevice>    drawn;
  for (const DrawnDevice& device : stage.drawnDevices()) {
    if (device.device().kind() == DeviceKind::AUDIO_DAC || device.device().kind() == DeviceKind::LOUDSPEAKER) {
      drawn.push_back(device);
    }
  }
  REQUIRE(sounds.size() == 2);
  REQUIRE(drawn.size() == 2);
  for (size_t place = 0; place < drawn.size(); place++) {
    CHECK(isInside(drawn[place].frame(), sounds[place]));
    CHECK(isInside(drawn[place].name(), sounds[place]));
  }
  CHECK_FALSE(sounds[0].meets(sounds[1]));
}

TEST_CASE("RoomStage gives the HyType its place, and none to the devices nor the cable while they are not shown") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  wire(HYTYPE, AltoPortrait::SCREEN, IPAD_LANDSCAPE, &stage);
  CHECK(labelsOf(stage.helpPlaces()) == std::vector<std::string>({ "About the Ethernet", "About the HyType" }));
  stage.showWiring(false);
  CHECK(stage.helpPlaces().empty());
}

TEST_CASE("RoomStage leaves to each drawn Alto what it covers of its Dover") {
  for (const AltoPage& page : { IPAD_LANDSCAPE, IPHONE_PORTRAIT, IPHONE_LANDSCAPE, WEB_RETINA }) {
    for (AltoPortrait portrait : { AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
      MachineFocusSpy focus;
      RoomStage       stage(&focus, 2, ALTO);
      wire(", \"printer\": \"dover\"", portrait, page, &stage);
      const std::vector<PageRect> dovers = buttonsOf("printers", stage.helpPlaces());
      REQUIRE(dovers.size() == 1);
      const ScreenPlacement placed = stage.placement();
      CHECK(dovers[0].width() > 0);
      CHECK_FALSE(dovers[0].meets(placed.framesOf(0).body()));
    }
  }
}

TEST_CASE("RoomStage gives the Ethernet the width of a finger around its name") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  wire("", AltoPortrait::SCREEN, IPHONE_PORTRAIT, &stage);
  const std::vector<PageRect> ethernet = buttonsOf("ethernet", stage.helpPlaces());
  REQUIRE(ethernet.size() == 1);
  CHECK(ethernet[0].height() == doctest::Approx(44));
  CHECK(isInside(stage.schematic().cableName().front(), ethernet[0]));
}
