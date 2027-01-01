#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/AltoLights.hpp"
#include "room/RoomStage.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>


static const double      ROUNDS = 1e-6;
static const std::string FULL   = "{\"label\": \"Full\", \"drive0\": null, \"drive1\": \"blank\", \"trident0\": \"blank T-80\", \"trident1\": \"blank T-300\", \"printer\": \"dover\", \"playsAudioDAC\": true, \"utilityPort\": \"loudspeaker\"}";
static const std::string PLAIN  = "{\"label\": \"Plain\", \"drive0\": null}";

static const std::string WITH_A_PACK = "{\"label\": \"Disk\", \"drive0\": \"disks/diablo/games.dsk\"}";

static void open(const std::string& machines, AltoPortrait portrait, RoomStage* stage) {
  stage->resize(IPAD_LANDSCAPE.rect(), IPAD_LANDSCAPE.rect(), 2);
  stage->wire(RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [" + machines + "]}")));
  stage->showWiring(true);
  stage->drawAltosAs(portrait);
}

static std::vector<int> lightsOf(int machine, const RoomStage& stage) {
  std::vector<int> lights;
  for (const DeviceLight& light : stage.lights()) {
    if (light.machine() == machine) {
      lights.push_back(light.light());
    }
  }
  std::sort(lights.begin(), lights.end());
  return lights;
}

static DeviceLight lightOf(int index, const RoomStage& stage) {
  for (const DeviceLight& light : stage.lights()) {
    if (light.light() == index) {
      return light;
    }
  }
  throw std::logic_error("no such light");
}

static const std::vector<int> OF_THE_DEVICES = { AltoLights::SECOND_DIABLO, AltoLights::AUDIO_DAC, AltoLights::LOUDSPEAKER, AltoLights::FIRST_TRIDENT, AltoLights::FIRST_TRIDENT + 1, AltoLights::DOVER };
static const std::vector<int> OF_THE_WHOLE   = { AltoLights::FIRST_DIABLO, AltoLights::SECOND_DIABLO, AltoLights::AUDIO_DAC, AltoLights::LOUDSPEAKER, AltoLights::FIRST_TRIDENT, AltoLights::FIRST_TRIDENT + 1, AltoLights::DOVER };

TEST_CASE("RoomStage gives a light to each device with its icon or its drawing, and to the first drive where the cabinet is drawn") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  open(PLAIN + ", " + FULL, AltoPortrait::SCREEN, &stage);
  CHECK(lightsOf(0, stage).empty());
  CHECK(lightsOf(1, stage) == OF_THE_DEVICES);
  stage.drawAltosAs(AltoPortrait::WITH_KEYBOARD);
  CHECK(lightsOf(0, stage).empty());
  CHECK(lightsOf(1, stage) == OF_THE_DEVICES);
  stage.drawAltosAs(AltoPortrait::WHOLE);
  CHECK(lightsOf(0, stage) == std::vector<int>({ AltoLights::FIRST_DIABLO }));
  CHECK(lightsOf(1, stage) == OF_THE_WHOLE);
}

TEST_CASE("RoomStage keeps the light of the first drive with the cable and the devices hidden, and has none with an Alto alone") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  open(PLAIN + ", " + FULL, AltoPortrait::WHOLE, &stage);
  stage.showWiring(false);
  CHECK(lightsOf(1, stage) == std::vector<int>({ AltoLights::FIRST_DIABLO }));
  stage.showWiring(true);
  stage.toggleAlone(1);
  CHECK(stage.lights().empty());
}

TEST_CASE("RoomStage gives the first drive with a pack one light in every portrait, and none to an Alto with no pack while its cabinet is not drawn") {
  for (const AltoPortrait portrait : { AltoPortrait::SCREEN, AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 2, ALTO);
    open(WITH_A_PACK + ", " + PLAIN, portrait, &stage);
    CHECK(lightsOf(0, stage) == std::vector<int>({ AltoLights::FIRST_DIABLO }));
    CHECK(lightsOf(1, stage).size() == (portrait == AltoPortrait::WHOLE ? 1 : 0));
  }
}

TEST_CASE("RoomStage puts the light of the first drive, with its name, on the front of the desk that hides it, off the keyboard and the mouse") {
  for (const AltoPage& page : { IPAD_LANDSCAPE, IPHONE_PORTRAIT, WEB_RETINA }) {
    for (const int machines : { 1, 4 }) {
      MachineFocusSpy focus;
      RoomStage       stage(&focus, machines, ALTO);
      std::string     altos = WITH_A_PACK;
      for (int machine = 1; machine < machines; machine++) {
        altos += ", " + PLAIN;
      }
      open(altos, AltoPortrait::WITH_KEYBOARD, &stage);
      stage.resize(page.rect(), page.rect(), 2);
      const PageRect body = stage.placement().framesOf(0).body();
      const PageRect lamp = lightOf(AltoLights::FIRST_DIABLO, stage).lamp();
      REQUIRE(stage.drawnDevices().size() == 1);
      const PageRect name = stage.drawnDevices()[0].name();
      CHECK(stage.drawnDevices()[0].device().name() == "Diablo 31");
      CHECK(name.minX() >= lamp.maxX());
      for (const PageRect& place : { lamp, name }) {
        CHECK(place.minX() >= body.minX());
        CHECK(place.maxX() <= body.maxX());
        CHECK(place.maxY() <= body.maxY() + ROUNDS);
        CHECK(place.minY() >= AltoDrawing::keyboardIn(body).maxY());
        CHECK_FALSE(place.meets(AltoDrawing::mouseIn(body)));
      }
      stage.showWiring(false);
      CHECK(stage.lights().empty());
      CHECK(stage.drawnDevices().empty());
    }
  }
}

TEST_CASE("RoomStage puts each light on its icon's corner, or inside its drawn device") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(FULL, AltoPortrait::SCREEN, &stage);
  for (const PlacedDevice& device : stage.schematic().devices()) {
    const int index = AltoLights::indexOf(device.device());
    if (index != AltoLights::NONE) {
      CHECK(lightOf(index, stage).lamp().midX() == doctest::Approx(device.icon().maxX()));
      CHECK(lightOf(index, stage).lamp().midY() == doctest::Approx(device.icon().minY()));
    }
  }
  for (const AltoPortrait portrait : { AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    stage.drawAltosAs(portrait);
    for (const DrawnDevice& device : stage.drawnDevices()) {
      const int index = AltoLights::indexOf(device.device());
      if (index != AltoLights::NONE) {
        CHECK(device.frame().contains(PagePoint(lightOf(index, stage).lamp().midX(), lightOf(index, stage).lamp().midY())));
      }
    }
  }
  CHECK(lightOf(AltoLights::FIRST_DIABLO, stage).lamp().minY() > lightOf(AltoLights::SECOND_DIABLO, stage).lamp().maxY() - ROUNDS);
}

TEST_CASE("RoomStage gives waves to the sound devices only, that start at the device and pass under the devices, their names and the screens") {
  for (const AltoPortrait portrait : { AltoPortrait::SCREEN, AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 1, ALTO);
    open(FULL, portrait, &stage);
    for (const DeviceLight& light : stage.lights()) {
      CHECK(light.hasWaves() == AltoLights::isSound(light.light()));
      if (light.hasWaves()) {
        const SoundWaves& waves     = light.waves();
        bool              isCovered = false;
        for (const PageRect& cover : waves.covers()) {
          isCovered = isCovered || cover.contains(waves.centre());
        }
        CHECK(isCovered);
        CHECK(waves.nearest() > 0);
        CHECK(waves.farthest() > waves.nearest());
      }
    }
  }
}

TEST_CASE("RoomStage gives the place of the printed sheets of each Dover, in its box where it is drawn and by its icon where it is not, and none where no device shows") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  open(PLAIN + ", " + FULL, AltoPortrait::SCREEN, &stage);
  CHECK(stage.printedSheets().size() == 1);
  CHECK(stage.printedSheets()[0].machine() == 1);
  CHECK_FALSE(stage.printedSheets()[0].hasBox());
  for (const AltoPortrait portrait : { AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    stage.drawAltosAs(portrait);
    CHECK(stage.printedSheets().size() == 1);
    CHECK(stage.printedSheets()[0].machine() == 1);
    CHECK(stage.printedSheets()[0].hasBox());
  }
  stage.showWiring(false);
  CHECK(stage.printedSheets().empty());
  stage.showWiring(true);
  stage.toggleAlone(1);
  CHECK(stage.printedSheets().empty());
}

TEST_CASE("RoomStage gives the place of the count of sheets of each HyType too, by its icon and on its drawing, and none where no device shows") {
  const std::string gypsy = "{\"label\": \"Gypsy\", \"drive0\": null, \"utilityPort\": \"hytype\"}";
  for (const AltoPortrait portrait : { AltoPortrait::SCREEN, AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    MachineFocusSpy focus;
    RoomStage       stage(&focus, 3, ALTO);
    open(PLAIN + ", " + FULL + ", " + gypsy, portrait, &stage);
    REQUIRE(stage.printedSheets().size() == 2);
    CHECK(stage.printedSheets()[0].machine() == 1);
    CHECK(stage.printedSheets()[1].machine() == 2);
    CHECK_FALSE(stage.printedSheets()[1].hasBox());
    stage.showWiring(false);
    CHECK(stage.printedSheets().empty());
  }
}

TEST_CASE("RoomStage gives a light to the transceiver of each Alto on the cable, inside it, in every portrait, and none to an Alto off the cable or with the cable hidden") {
  const std::string first  = "{\"label\": \"First\", \"drive0\": null, \"hostAddress\": \"101\"}";
  const std::string second = "{\"label\": \"Second\", \"drive0\": null, \"hostAddress\": \"102\"}";
  MachineFocusSpy   focus;
  RoomStage         stage(&focus, 3, ALTO);
  open(first + ", " + second + ", " + PLAIN, AltoPortrait::SCREEN, &stage);
  for (const AltoPortrait portrait : { AltoPortrait::SCREEN, AltoPortrait::WITH_KEYBOARD, AltoPortrait::WHOLE }) {
    stage.drawAltosAs(portrait);
    const std::vector<PageRect> transceivers = stage.schematic().transceivers();
    std::vector<int>            lit;
    for (const DeviceLight& light : stage.lights()) {
      if (light.light() == AltoLights::TRANSCEIVER) {
        const PageRect& transceiver = transceivers[lit.size()];
        CHECK(light.lamp().midX() == doctest::Approx(transceiver.midX()));
        CHECK(light.lamp().midY() == doctest::Approx(transceiver.midY()));
        CHECK(light.lamp().width() < transceiver.width());
        lit.push_back(light.machine());
      }
    }
    CHECK(lit == std::vector<int>({ 0, 1 }));
  }
  stage.drawAltosAs(AltoPortrait::SCREEN);
  stage.showWiring(false);
  CHECK(stage.lights().empty());
}
