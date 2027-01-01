#include "doctest.h"

#include "SetupSetting.hpp"
#include "SetupValues.hpp"


TEST_CASE("SetupValues are the same whatever the order they were given in") {
  const SetupValues one   = SetupValues().with(SetupSetting::ALTOS, "whole").withSwitch(SetupSetting::TITLE_BARS, false);
  const SetupValues other = SetupValues().withSwitch(SetupSetting::TITLE_BARS, false).with(SetupSetting::ALTOS, "whole");
  CHECK(one.areThoseOf(other));
  CHECK_FALSE(one.areThoseOf(other.withSwitch(SetupSetting::TITLE_BARS, true)));
  CHECK_FALSE(one.areThoseOf(other.without(SetupSetting::ALTOS)));
}

TEST_CASE("SetupValues over others keep their own, and take from the others those they do not have") {
  const SetupValues mine   = SetupValues().withSwitch(SetupSetting::TITLE_BARS, false);
  const SetupValues others = SetupValues().withSwitch(SetupSetting::TITLE_BARS, true).with(SetupSetting::BORDER, "white");
  CHECK(mine.over(others).areThoseOf(SetupValues().withSwitch(SetupSetting::TITLE_BARS, false).with(SetupSetting::BORDER, "white")));
}

TEST_CASE("SetupValues of Interim have everything on, only the screens of the Altos, the background of the room and a black border") {
  const SetupValues standard = SetupValues::ofInterim();
  for (const SetupSetting& setting : SetupSetting::all()) {
    CAPTURE(setting.name());
    CHECK(standard.has(setting.name()));
  }
  CHECK(standard.isOn(SetupSetting::HARDWARE_SOUND));
  CHECK(standard.isOn(SetupSetting::FANS_AND_MOTORS));
  CHECK(standard.word(SetupSetting::ALTOS) == "screen");
  CHECK(standard.word(SetupSetting::BACKGROUND) == "room");
  CHECK(standard.word(SetupSetting::BORDER) == "black");
}
