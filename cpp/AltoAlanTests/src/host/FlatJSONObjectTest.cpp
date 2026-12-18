#include "doctest.h"

#include "FlatJSONObject.hpp"

#include <stdexcept>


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
  CHECK(object.boolean("featured"));
  CHECK(object.isBoolean("hidden"));
  CHECK_FALSE(object.boolean("hidden"));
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
  CHECK_THROWS_AS(object.boolean("name"), std::out_of_range);
  CHECK_THROWS_AS(object.boolean("featured"), std::out_of_range);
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

TEST_CASE("FlatJSONObject refuses a value that is not a string, a boolean or null, as numbers and nested objects") {
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"cylinders\": 203}"), "expected a string, true, false or null at character 15", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"on\": True}"), "expected a string, true, false or null at character 8", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"run\": {}}"), "expected a string, true, false or null at character 9", std::invalid_argument);
  CHECK_THROWS_WITH_AS(FlatJSONObject("{\"drive1\": nul}"), "expected a string, true, false or null at character 12", std::invalid_argument);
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
