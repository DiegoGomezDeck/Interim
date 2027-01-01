#include "doctest.h"

#include "FlatJSONObject.hpp"
#include "RoomJSON.hpp"
#include "SetupJSON.hpp"
#include "SetupSetting.hpp"
#include "SetupValues.hpp"

#include <string>


static SetupValues valuesOf(const std::string& json) {
  return SetupJSON::read(FlatJSONObject(json));
}

TEST_CASE("SetupJSON reads the switches as true or false and the looks as the name of the chosen one") {
  const SetupValues values = valuesOf(R"json({"titleBars": false, "hardwareSound": true, "altos": "whole", "background": "beige"})json");
  CHECK_FALSE(values.isOn(SetupSetting::TITLE_BARS));
  CHECK(values.isOn(SetupSetting::HARDWARE_SOUND));
  CHECK(values.word(SetupSetting::ALTOS) == "whole");
  CHECK(values.word(SetupSetting::BACKGROUND) == "beige");
  CHECK_FALSE(values.has(SetupSetting::BORDER));
}

TEST_CASE("SetupJSON passes over what this Interim does not know, as a snapshot passes over an unknown name") {
  CHECK(valuesOf(R"json({"smell": true, "altos": "hologram", "titleBars": "yes", "border": null})json").isEmpty());
}

TEST_CASE("SetupJSON writes what it reads") {
  const SetupValues values = valuesOf(R"json({"border": "none", "titleBars": false, "altos": "keyboard"})json");
  CHECK(SetupJSON::textOf(values) == R"json({"titleBars": false, "altos": "keyboard", "border": "none"})json");
  CHECK(valuesOf(SetupJSON::textOf(values)).areThoseOf(values));
  CHECK(SetupJSON::textOf(SetupValues()) == "{}");
}

TEST_CASE("SetupJSON reads the setup that a room or a run proposes, none by default") {
  const Room room = RoomJSON::read("x.json", R"json({"setup": {"hardwareSound": false}, "machines": [{"label": "101", "drive0": null}]})json");
  const Room run  = RoomJSON::read("x.json", R"json({"setup": {"altos": "whole"}, "drive0": null})json");
  CHECK_FALSE(room.setup().isOn(SetupSetting::HARDWARE_SOUND));
  CHECK(run.setup().word(SetupSetting::ALTOS) == "whole");
  CHECK(run.withEntry("story").withSnapshots({}).withBackportLabel("Port").setup().areThoseOf(run.setup()));
  CHECK(RoomJSON::read("x.json", R"json({"drive0": null})json").setup().isEmpty());
  CHECK(RoomJSON::read("x.json", R"json({"setup": true, "drive0": null})json").setup().isEmpty());
}

TEST_CASE("SetupJSON puts the values in the text of a room, in place of those it had, and leaves the rest as it was written") {
  const SetupValues values = valuesOf(R"json({"titleBars": false})json");
  CHECK(SetupJSON::putIn("{\n  \"name\": \"Games\",\n  \"drive0\": null\n}\n", values) == "{\"setup\": {\"titleBars\": false},\n  \"name\": \"Games\",\n  \"drive0\": null\n}\n");
  CHECK(SetupJSON::putIn(R"json({"name": "Games", "setup": {"altos": "whole"}, "drive0": null})json", values) == R"json({"name": "Games", "setup": {"titleBars": false}, "drive0": null})json");
  CHECK(SetupJSON::putIn("{}", values) == R"json({"setup": {"titleBars": false}})json");
}

TEST_CASE("SetupJSON reads no values in a text that is not JSON") {
  CHECK(SetupJSON::readText("").isEmpty());
  CHECK(SetupJSON::readText("[").isEmpty());
  CHECK(SetupJSON::readText(R"json({"altos": "whole"})json").word(SetupSetting::ALTOS) == "whole");
}
