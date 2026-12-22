#include "doctest.h"

#include "JSON.hpp"

#include <string>


TEST_CASE("JSON reads the literals, numbers and strings of a WebDriver answer") {
  CHECK(JSON::parse("null").isNull());
  CHECK(JSON::parse("true").asBoolean());
  CHECK_FALSE(JSON::parse("false").asBoolean());
  CHECK(JSON::parse("-12.5e1").asNumber() == -125.0);
  CHECK(JSON::parse("\"a \\\"b\\\" \\\\ \\/ \\n\\t\"").asString() == "a \"b\" \\ / \n\t");
}

TEST_CASE("JSON reads a \\u escape as UTF-8, a surrogate pair as one character") {
  CHECK(JSON::parse("\"\\u00e9\\u2026\"").asString() == "\xC3\xA9\xE2\x80\xA6");
  CHECK(JSON::parse("\"\\ud83d\\ude00\"").asString() == "\xF0\x9F\x98\x80");
}

TEST_CASE("JSON reads arrays and objects, the members of an object in their order") {
  const JSON value = JSON::parse(" { \"value\" : { \"b\" : [1, \"two\", null], \"a\" : {} } } ");
  CHECK(value["value"]["b"].size() == 3);
  CHECK(value["value"]["b"][1].asString() == "two");
  CHECK(value["value"].keys() == std::vector<std::string>{ "b", "a" });
  CHECK(value["value"].has("a"));
  CHECK_FALSE(value["value"].has("c"));
  CHECK(value["value"]["c"].isNull());
}

TEST_CASE("JSON refuses text that is not JSON, saying where") {
  CHECK_THROWS_WITH(JSON::parse("{ \"name\": "), "not JSON at character 10");
  CHECK_THROWS_WITH(JSON::parse("[1] 2"), "not JSON at character 4");
}

TEST_CASE("JSON writes itself as JavaScript's JSON.stringify does, with no spaces") {
  const JSON value = JSON::object({ { "text", "a\"b\\c\n\x01" }, { "list", JSON::array({ 1, true, JSON() }) }, { "none", JSON::object({}) } });
  CHECK(value.stringify() == "{\"text\":\"a\\\"b\\\\c\\n\\u0001\",\"list\":[1,true,null],\"none\":{}}");
}

TEST_CASE("JSON writes a number as JavaScript does: whole numbers without a point, others in the fewest digits that read back") {
  CHECK(JSON(606).stringify() == "606");
  CHECK(JSON(-0.5).stringify() == "-0.5");
  CHECK(JSON(0.1 + 0.2).stringify() == "0.30000000000000004");
  CHECK(JSON(1.05).stringify() == "1.05");
  CHECK(JSON(60000000.0).stringify() == "60000000");
}

TEST_CASE("JSON values are equal when their kinds, contents and members, in order, are") {
  CHECK(JSON::parse("{\"a\":[1,\"x\"],\"b\":null}") == JSON::object({ { "a", JSON::array({ 1, "x" }) }, { "b", JSON() } }));
  CHECK_FALSE(JSON::parse("{\"a\":1,\"b\":2}") == JSON::parse("{\"b\":2,\"a\":1}"));
  CHECK_FALSE(JSON::parse("1") == JSON::parse("\"1\""));
}

TEST_CASE("JSON grows: an array adds an item, an object sets a member, replacing one of the same key in its place") {
  JSON list = JSON::array({});
  list.add("one");
  JSON object = JSON::object({ { "a", 1 }, { "b", 2 } });
  object.set("a", 3);
  object.set("c", 4);
  CHECK(list.stringify() == "[\"one\"]");
  CHECK(object.stringify() == "{\"a\":3,\"b\":2,\"c\":4}");
}
