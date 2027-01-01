#include "doctest.h"

#include "SetupSetting.hpp"
#include "SetupValues.hpp"
#include "setup/KeptSetup.hpp"

#include <string>


static SetupValues silent() {
  return SetupValues().withSwitch(SetupSetting::HARDWARE_SOUND, false);
}

static SetupValues whole() {
  return SetupValues().with(SetupSetting::ALTOS, "whole");
}

TEST_CASE("KeptSetup of a room never started is empty and comes with the skip marked") {
  CHECK(KeptSetup::none().isEmpty());
  CHECK(KeptSetup::none().skips());
  CHECK_FALSE(KeptSetup::none().hasAnswered(silent()));
}

TEST_CASE("KeptSetup keeps the values, the skip and every proposal answered, and reads what it wrote") {
  const KeptSetup kept = KeptSetup::none().with(silent(), false).answering(whole()).answering(silent()).answering(whole());
  const KeptSetup read = KeptSetup::read(kept.text());
  CHECK_FALSE(read.isEmpty());
  CHECK(read.values().areThoseOf(silent().over(SetupValues::ofInterim())));
  CHECK_FALSE(read.skips());
  CHECK(read.hasAnswered(silent()));
  CHECK(read.hasAnswered(whole()));
  CHECK_FALSE(read.hasAnswered(silent().over(whole())));
  CHECK(read.text() == kept.text());
}

TEST_CASE("KeptSetup writes one object with the names of the JSON of a room") {
  const std::string text = KeptSetup::none().with(SetupValues(), true).answering(whole()).text();
  CHECK(text == R"json({"setup": {"titleBars": true, "cableAndDevices": true, "hardwareSound": true, "fansAndMotors": true, "roomButton": true, "altos": "screen", "background": "room", "border": "black"}, "skipsSetup": true, "answered": [{"altos": "whole"}]})json");
}

TEST_CASE("KeptSetup of a text it cannot read is as if nothing was kept") {
  CHECK(KeptSetup::read("").isEmpty());
  CHECK(KeptSetup::read("not JSON").isEmpty());
  CHECK(KeptSetup::read(R"json({"setup": 3})json").isEmpty());
  CHECK(KeptSetup::read(R"json({"skipsSetup": false})json").isEmpty());
}

TEST_CASE("KeptSetup written before a setting existed has it as Interim does") {
  const KeptSetup kept = KeptSetup::read(R"json({"setup": {"titleBars": false}})json");
  CHECK_FALSE(kept.values().isOn(SetupSetting::TITLE_BARS));
  CHECK(kept.values().word(SetupSetting::BORDER) == "black");
  CHECK(kept.skips());
}

TEST_CASE("KeptSetup has nothing to answer in an empty proposal") {
  CHECK_FALSE(KeptSetup::none().with(silent(), true).answering(SetupValues()).hasAnswered(SetupValues()));
}
