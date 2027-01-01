#include "doctest.h"

#include "SetupSetting.hpp"
#include "SetupValues.hpp"
#include "setup/KeptSetup.hpp"
#include "setup/RoomSetup.hpp"
#include "setup/SetupText.hpp"


TEST_CASE("SetupText says where the values come from") {
  CHECK(SetupText::ofASnapshot().origin(SetupOrigin::PROPOSED) == "As this snapshot proposes");
  CHECK(SetupText::ofADemo().origin(SetupOrigin::PROPOSED) == "As this demo proposes");
  CHECK(SetupText::ofADemo().origin(SetupOrigin::LAST_DEMO) == "As in your last demo");
  CHECK(SetupText::ofADemo().origin(SetupOrigin::YOURS) == "Yours");
  CHECK(SetupText::ofADemo().origin(SetupOrigin::INTERIM) == "");
}

TEST_CASE("SetupText counts what is not yours and names who proposes it") {
  CHECK(SetupText::ofASnapshot().differences(1) == "1 setting that is not yours");
  CHECK(SetupText::ofASnapshot().differences(4) == "4 settings that are not yours");
  CHECK(SetupText::ofASnapshot().comesWith() == "This snapshot comes with ");
  CHECK(SetupText::takeYoursBack() == "Back to yours");
  CHECK(SetupText::ofASnapshot().take() == "Use the snapshot’s");
  CHECK(SetupText::ofADemo().take() == "Use the demo’s");
}

TEST_CASE("SetupText marks each setting that differs with what is proposed, and no other") {
  const SetupValues proposal = SetupValues().withSwitch(SetupSetting::HARDWARE_SOUND, false).with(SetupSetting::ALTOS, "whole");
  const RoomSetup   setup(KeptSetup::none().with(SetupValues(), true), SetupValues(), proposal);
  CHECK(SetupText::ofASnapshot().proposed(setup, SetupSetting::HARDWARE_SOUND) == "Snapshot: off");
  CHECK(SetupText::ofADemo().proposed(setup, SetupSetting::ALTOS) == "Demo: Whole Alto");
  CHECK(SetupText::ofADemo().proposed(setup, SetupSetting::BORDER) == "");
}

TEST_CASE("SetupText has a label for every word of every setting") {
  for (const SetupSetting& setting : SetupSetting::all()) {
    for (const std::string& word : setting.words()) {
      CHECK_FALSE(SetupText::wordLabel(word) == word);
    }
  }
}

TEST_CASE("SetupText tells what skipping does with starts to choose and without them") {
  CHECK(SetupText::aboutSkipping(true) == "The room runs as soon as you choose a start");
  CHECK(SetupText::aboutSkipping(false) == "This demo starts at once");
}
