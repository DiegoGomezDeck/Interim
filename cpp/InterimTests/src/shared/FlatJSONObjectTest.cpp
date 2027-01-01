#include "doctest.h"

#include "FlatJSONObject.hpp"

#include <stdexcept>
#include <vector>


TEST_CASE("FlatJSONObject reads the text of each key of an object of strings") {
  const FlatJSONObject object("{\"name\": \"Games\", \"drive0\": \"disks/games.dsk\"}");
  CHECK(object.text("name") == "Games");
  CHECK(object.text("drive0") == "disks/games.dsk");
}

TEST_CASE("FlatJSONObject knows the keys it has, also those whose value is null") {
  const FlatJSONObject object("{\"drive0\": \"games.dsk\", \"drive1\": null}");
  CHECK(object.has("drive0"));
  CHECK(object.has("drive1"));
  CHECK_FALSE(object.has("screenshot"));
}

TEST_CASE("FlatJSONObject tells a null value from a text") {
  const FlatJSONObject object("{\"drive0\": \"games.dsk\", \"drive1\": null}");
  CHECK(object.isNull("drive1"));
  CHECK_FALSE(object.isNull("drive0"));
}

TEST_CASE("FlatJSONObject reads the booleans true and false") {
  const FlatJSONObject object("{\"featured\": true, \"hidden\": false}");
  CHECK(object.isBoolean("featured"));
  CHECK(object.flag("featured"));
  CHECK(object.isBoolean("hidden"));
  CHECK_FALSE(object.flag("hidden"));
}

TEST_CASE("FlatJSONObject knows the keys whose value is a boolean, and tells them from a text or null") {
  const FlatJSONObject object("{\"featured\": true, \"name\": \"true\", \"drive1\": null}");
  CHECK(object.has("featured"));
  CHECK_FALSE(object.isNull("featured"));
  CHECK_FALSE(object.isBoolean("name"));
  CHECK_FALSE(object.isBoolean("drive1"));
  CHECK_FALSE(object.isBoolean("screenshot"));
}

TEST_CASE("FlatJSONObject keeps the last value of a key given twice, a boolean or not") {
  const FlatJSONObject toText("{\"featured\": true, \"featured\": \"yes\"}");
  CHECK_FALSE(toText.isBoolean("featured"));
  CHECK(toText.text("featured") == "yes");
  const FlatJSONObject toBoolean("{\"featured\": null, \"featured\": false}");
  CHECK(toBoolean.isBoolean("featured"));
  CHECK_FALSE(toBoolean.isNull("featured"));
}

TEST_CASE("FlatJSONObject refuses the boolean of a key whose value is not one") {
  const FlatJSONObject object("{\"name\": \"Games\"}");
  CHECK_THROWS_AS(object.flag("name"), std::out_of_range);
  CHECK_THROWS_AS(object.flag("featured"), std::out_of_range);
}

TEST_CASE("FlatJSONObject answers a default for a key that is absent, null or empty, as JavaScript's || does") {
  const FlatJSONObject object("{\"help\": \"\", \"drive1\": null, \"system\": \"Alto I\"}");
  CHECK(object.textOr("help", "none") == "none");
  CHECK(object.textOr("drive1", "none") == "none");
  CHECK(object.textOr("screenshot", "none") == "none");
  CHECK(object.textOr("system", "Alto II XM") == "Alto I");
}

TEST_CASE("FlatJSONObject skips the whitespace JSON allows between its tokens") {
  const FlatJSONObject object(" \n\t{\r\n  \"name\" :\t\"Games\" ,\n  \"drive1\"  :  null \n}\n ");
  CHECK(object.text("name") == "Games");
  CHECK(object.isNull("drive1"));
}

TEST_CASE("FlatJSONObject reads an empty object") {
  const FlatJSONObject object("{}");
  CHECK_FALSE(object.has("name"));
}

TEST_CASE("FlatJSONObject unescapes quotes, backslashes, slashes and control characters") {
  const FlatJSONObject object("{\"help\": \"type \\\"?\\\" \\\\ a\\/b\\nnext\\tline\\r\\b\\f\"}");
  CHECK(object.text("help") == "type \"?\" \\ a/b\nnext\tline\r\b\f");
}

TEST_CASE("FlatJSONObject unescapes \\u of an ASCII character") {
  const FlatJSONObject object("{\"help\": \"\\u0041lto \\u0060?\\u0060\"}");
  CHECK(object.text("help") == "Alto `?`");
}

TEST_CASE("FlatJSONObject unescapes \\u of a character beyond ASCII as UTF-8") {
  const FlatJSONObject object("{\"help\": \"\\u00b7 \\u2190\"}");
  CHECK(object.text("help") == "\xC2\xB7 \xE2\x86\x90");
}

TEST_CASE("FlatJSONObject unescapes \\u with uppercase hexadecimal digits too, as JSON allows") {
  const FlatJSONObject object("{\"help\": \"\\u00B7 \\u21Ab\"}");
  CHECK(object.text("help") == "\xC2\xB7 \xE2\x86\xAB");
}

TEST_CASE("FlatJSONObject keeps the UTF-8 of a text as it is") {
  const FlatJSONObject object("{\"help\": \"Mouse \xC2\xB7 left RED\"}");
  CHECK(object.text("help") == "Mouse \xC2\xB7 left RED");
}

TEST_CASE("FlatJSONObject keeps the last value of a key given twice, as JSON.parse does") {
  const FlatJSONObject object("{\"name\": \"first\", \"name\": \"second\"}");
  CHECK(object.text("name") == "second");
}

TEST_CASE("FlatJSONObject refuses a text that is not an object, saying where it stopped") {
  CHECK_THROWS_WITH_AS(FlatJSONObject("[]"), "expected { at character 1", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject(""), "expected { at character 1", std::invalid_argument);
}

TEST_CASE("FlatJSONObject refuses an object that does not end") {
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"name\": \"Games\""), "expected , or } at character 17", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"name\": \"Games"), "the text does not end at character 16", std::invalid_argument);
}

TEST_CASE("FlatJSONObject refuses anything after the object") {
  CHECK_THROWS_WITH_AS(FlatJSONObject("{} {}"), "expected the end at character 4", std::invalid_argument);
}

TEST_CASE("FlatJSONObject refuses a key that is not a string and a missing colon") {
  CHECK_THROWS_WITH_AS(FlatJSONObject("{name: \"Games\"}"), "expected \" at character 2", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"name\" \"Games\"}"), "expected : at character 9", std::invalid_argument);
}

TEST_CASE("FlatJSONObject refuses a value that is not a string, a boolean, null or a list of objects, as numbers and nested objects") {
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"cylinders\": 203}"), "expected a string, true, false, null, an object or a list at character 15", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"on\": True}"), "expected a string, true, false, null, an object or a list at character 8", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"drive1\": nul}"), "expected a string, true, false, null, an object or a list at character 12", std::invalid_argument);
}

TEST_CASE("FlatJSONObject reads a list of flat objects, in order") {
  const FlatJSONObject                object("{\"commands\": [{\"label\": \"Help\", \"text\": \"?\"}, {\"label\": \"Smalltalk\", \"text\": \"resume xmsmall.boot\", \"shown\": true}]}");
  const std::vector<FlatJSONObject>& commands = object.list("commands");
  REQUIRE(commands.size() == 2);
  CHECK(commands[0].text("label") == "Help");
  CHECK(commands[0].text("text") == "?");
  CHECK(commands[1].text("text") == "resume xmsmall.boot");
  CHECK(commands[1].flag("shown"));
}

TEST_CASE("FlatJSONObject reads an empty list, with the whitespace JSON allows") {
  const FlatJSONObject object("{\"commands\": [ \n ], \"name\": \"Games\"}");
  CHECK(object.list("commands").empty());
  CHECK(object.text("name") == "Games");
  const FlatJSONObject spaced("{\"commands\": [ {} ,\n\t{\"text\": \"?\"} ]}");
  CHECK(spaced.list("commands").size() == 2);
}

TEST_CASE("FlatJSONObject knows the keys whose value is a list, and tells them from a text, a boolean or null") {
  const FlatJSONObject object("{\"commands\": [], \"name\": \"Games\", \"featured\": true, \"drive1\": null}");
  CHECK(object.has("commands"));
  CHECK(object.isList("commands"));
  CHECK_FALSE(object.isNull("commands"));
  CHECK_FALSE(object.isBoolean("commands"));
  CHECK_FALSE(object.isList("name"));
  CHECK_FALSE(object.isList("featured"));
  CHECK_FALSE(object.isList("drive1"));
  CHECK_FALSE(object.isList("help"));
}

TEST_CASE("FlatJSONObject keeps the last value of a key given twice, a list or not") {
  const FlatJSONObject toText("{\"commands\": [], \"commands\": \"?\"}");
  CHECK_FALSE(toText.isList("commands"));
  CHECK(toText.text("commands") == "?");
  const FlatJSONObject toList("{\"commands\": null, \"commands\": [{}]}");
  CHECK(toList.isList("commands"));
  CHECK_FALSE(toList.isNull("commands"));
}

TEST_CASE("FlatJSONObject refuses the list of a key whose value is not one") {
  const FlatJSONObject object("{\"name\": \"Games\"}");
  CHECK_THROWS_AS(object.list("name"), std::out_of_range);
  CHECK_THROWS_AS(object.list("commands"), std::out_of_range);
}

TEST_CASE("FlatJSONObject refuses a list of anything but objects or strings, or of both, and in the objects what it refuses in the object it reads, saying where it stopped") {
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"topics\": [true]}"), "expected { at character 13", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"topics\": [\"games\", {}]}"), "expected \" at character 22", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"topics\": [{}, \"games\"]}"), "expected { at character 17", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"commands\": [{\"text\": 1}]}"), "expected a string, true, false, null, an object or a list at character 24", std::invalid_argument);
}

TEST_CASE("FlatJSONObject reads a list in an object of a list, as a machine of a room lists its commands") {
  const FlatJSONObject               room("{\"machines\": [{\"label\": \"101\", \"commands\": [{\"label\": \"Start FTP\", \"text\": \"Ftp\"}, {\"label\": \"102\", \"text\": \"102#\"}]}, {\"label\": \"102\", \"commands\": []}]}");
  const std::vector<FlatJSONObject>& machines = room.list("machines");
  REQUIRE(machines.size() == 2);
  REQUIRE(machines[0].list("commands").size() == 2);
  CHECK(machines[0].list("commands")[1].text("text") == "102#");
  CHECK(machines[0].text("label") == "101");
  CHECK(machines[1].list("commands").empty());
}

TEST_CASE("FlatJSONObject reads a list of strings, in order, and tells it from a list of objects") {
  const FlatJSONObject object("{\"topics\": [ \"games\" ,\n\"network\" ], \"commands\": [{}], \"none\": [], \"name\": \"Maze War\"}");
  CHECK(object.textList("topics") == std::vector<std::string>{"games", "network"});
  CHECK(object.has("topics"));
  CHECK(object.isTextList("topics"));
  CHECK_FALSE(object.isList("topics"));
  CHECK(object.said("topics") == "a list");
  CHECK_FALSE(object.isTextList("commands"));
  CHECK_FALSE(object.isTextList("none"));
  CHECK_FALSE(object.isTextList("name"));
  CHECK_FALSE(object.isTextList("help"));
}

TEST_CASE("FlatJSONObject forgets a list of strings when its key is given again") {
  const FlatJSONObject object("{\"topics\": [\"games\"], \"topics\": null}");
  CHECK_FALSE(object.isTextList("topics"));
  CHECK(object.isNull("topics"));
}

TEST_CASE("FlatJSONObject refuses a list that does not end or ends in a comma") {
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"commands\": [{}"), "expected , or ] at character 17", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"commands\": [{} {}]}"), "expected , or ] at character 18", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"commands\": [{},]}"), "expected { at character 18", std::invalid_argument);
}

TEST_CASE("FlatJSONObject refuses a trailing comma, as JSON does") {
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"name\": \"Games\",}"), "expected \" at character 18", std::invalid_argument);
}

TEST_CASE("FlatJSONObject refuses an unknown escape, a short or wrong \\u and a raw control character") {
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"help\": \"\\x\"}"), "unknown escape \\x at character 11", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"help\": \"\\u00\"}"), "expected 4 hexadecimal digits at character 13", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"help\": \"\\u00g1\"}"), "expected 4 hexadecimal digits at character 13", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"help\": \"a\nb\"}"), "a control character in a string at character 12", std::invalid_argument);
}

TEST_CASE("FlatJSONObject refuses the text of a key it does not have") {
  const FlatJSONObject object("{\"drive1\": null}");
  CHECK_THROWS_AS(object.text("name"), std::out_of_range);
}

TEST_CASE("FlatJSONObject reads an object inside another") {
  const FlatJSONObject object(R"json({"setup": {"titleBars": false, "altos": "whole"}, "name": "Games"})json");
  CHECK(object.has("setup"));
  CHECK(object.isObject("setup"));
  CHECK_FALSE(object.isObject("name"));
  CHECK_FALSE(object.object("setup").flag("titleBars"));
  CHECK(object.object("setup").text("altos") == "whole");
  CHECK(object.text("name") == "Games");
  CHECK(object.said("setup") == "an object");
}
