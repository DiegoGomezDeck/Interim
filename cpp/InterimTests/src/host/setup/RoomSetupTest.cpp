#include "doctest.h"

#include "SetupSetting.hpp"
#include "SetupValues.hpp"
#include "setup/KeptSetup.hpp"
#include "setup/RoomSetup.hpp"


static SetupValues nothing() {
  return SetupValues();
}

static SetupValues silent() {
  return SetupValues().withSwitch(SetupSetting::HARDWARE_SOUND, false);
}

static SetupValues loud() {
  return SetupValues().withSwitch(SetupSetting::HARDWARE_SOUND, true);
}

static SetupValues whole() {
  return SetupValues().with(SetupSetting::ALTOS, "whole");
}

static KeptSetup yours(const SetupValues& values, bool skips) {
  return KeptSetup::none().with(values, skips);
}

TEST_CASE("RoomSetup of a room never started asks, whatever is proposed, with the skip marked") {
  const RoomSetup setup(KeptSetup::none(), nothing(), nothing());
  CHECK(setup.asks());
  CHECK(setup.skips());
  CHECK(setup.values().areThoseOf(SetupValues::ofInterim()));
  CHECK(setup.origin() == SetupOrigin::INTERIM);
}

TEST_CASE("RoomSetup of a room never started takes what is proposed, then what the last demo had, then what Interim has") {
  const RoomSetup setup(KeptSetup::none(), silent().with(SetupSetting::ALTOS, "keyboard"), whole());
  CHECK(setup.values().areThoseOf(whole().over(silent()).over(SetupValues::ofInterim())));
  CHECK(setup.origin() == SetupOrigin::PROPOSED);
  CHECK(setup.differences() == 0);
  CHECK(RoomSetup(KeptSetup::none(), silent(), nothing()).origin() == SetupOrigin::LAST_DEMO);
}

TEST_CASE("RoomSetup never turns on a sound that the last demo had off, and says which one it kept off") {
  const RoomSetup setup(KeptSetup::none(), silent(), loud().withSwitch(SetupSetting::FANS_AND_MOTORS, true));
  CHECK_FALSE(setup.values().isOn(SetupSetting::HARDWARE_SOUND));
  CHECK(setup.staysOff(SetupSetting::HARDWARE_SOUND));
  CHECK_FALSE(setup.staysOff(SetupSetting::FANS_AND_MOTORS));
}

TEST_CASE("RoomSetup lets a proposal turn on what makes no sound") {
  const RoomSetup setup(KeptSetup::none(), SetupValues().withSwitch(SetupSetting::TITLE_BARS, false), SetupValues().withSwitch(SetupSetting::TITLE_BARS, true));
  CHECK(setup.values().isOn(SetupSetting::TITLE_BARS));
  CHECK_FALSE(setup.staysOff(SetupSetting::TITLE_BARS));
}

TEST_CASE("RoomSetup keeps yours over what is proposed and over the last demo") {
  const RoomSetup setup(yours(silent(), true), whole(), loud());
  CHECK(setup.values().areThoseOf(silent().over(SetupValues::ofInterim())));
  CHECK(setup.origin() == SetupOrigin::YOURS);
  CHECK_FALSE(setup.staysOff(SetupSetting::HARDWARE_SOUND));
}

TEST_CASE("RoomSetup does not ask again where you skip it and nothing is proposed, or only what you have") {
  CHECK_FALSE(RoomSetup(yours(silent(), true), nothing(), nothing()).asks());
  CHECK_FALSE(RoomSetup(yours(silent(), true), nothing(), silent()).asks());
  CHECK(RoomSetup(yours(silent(), false), nothing(), silent()).asks());
}

TEST_CASE("RoomSetup asks once about a proposal that is not yours and marks each difference") {
  const SetupValues proposal = whole().over(loud()).withSwitch(SetupSetting::TITLE_BARS, true);
  const RoomSetup   setup(yours(silent(), true), nothing(), proposal);
  CHECK(setup.asks());
  CHECK(setup.differences() == 2);
  CHECK(setup.differs(SetupSetting::ALTOS));
  CHECK(setup.differs(SetupSetting::HARDWARE_SOUND));
  CHECK_FALSE(setup.differs(SetupSetting::TITLE_BARS));
  CHECK_FALSE(setup.differs(SetupSetting::BORDER));
  const KeptSetup answered = setup.started(setup.values(), true);
  CHECK_FALSE(RoomSetup(answered, nothing(), proposal).asks());
  CHECK(RoomSetup(answered, nothing(), whole()).asks());
}

TEST_CASE("RoomSetup takes the proposal over what is chosen, its sound too") {
  const RoomSetup   setup(yours(silent(), true), nothing(), loud());
  const SetupValues chosen = setup.values().with(SetupSetting::BORDER, "none");
  CHECK(setup.taking(chosen).areThoseOf(loud().over(chosen)));
}

TEST_CASE("RoomSetup started for the first time has answered what was proposed") {
  const RoomSetup first(KeptSetup::none(), nothing(), whole());
  const KeptSetup kept = first.started(first.values().with(SetupSetting::ALTOS, "screen"), true);
  CHECK_FALSE(RoomSetup(kept, nothing(), whole()).asks());
  CHECK(RoomSetup(kept, nothing(), whole()).differs(SetupSetting::ALTOS));
}
