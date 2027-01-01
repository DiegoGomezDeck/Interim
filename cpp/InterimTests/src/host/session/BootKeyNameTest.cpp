#include "doctest.h"

#include "BootKeyNames.hpp"
#include "input/AltoKey.hpp"
#include "session/BootKeyName.hpp"

#include <map>
#include <stdexcept>
#include <string>


TEST_CASE("BootKeyName finds the AltoKey of each name that a run may hold down as it boots") {
  const std::map<std::string, AltoKey> keys = {
    { "DIGIT_5", AltoKey::DIGIT_5 }, { "DIGIT_4", AltoKey::DIGIT_4 }, { "DIGIT_6", AltoKey::DIGIT_6 }, { "E", AltoKey::E },
    { "DIGIT_7", AltoKey::DIGIT_7 }, { "D", AltoKey::D }, { "U", AltoKey::U }, { "V", AltoKey::V },
    { "DIGIT_0", AltoKey::DIGIT_0 }, { "K", AltoKey::K }, { "MINUS", AltoKey::MINUS }, { "P", AltoKey::P },
    { "SLASH", AltoKey::SLASH }, { "BACKSLASH", AltoKey::BACKSLASH }, { "LF", AltoKey::LF }, { "BS", AltoKey::BS },
    { "DIGIT_3", AltoKey::DIGIT_3 }, { "DIGIT_2", AltoKey::DIGIT_2 }, { "W", AltoKey::W }, { "Q", AltoKey::Q },
    { "S", AltoKey::S }, { "A", AltoKey::A }, { "DIGIT_9", AltoKey::DIGIT_9 }, { "I", AltoKey::I },
    { "X", AltoKey::X }, { "O", AltoKey::O }, { "L", AltoKey::L }, { "COMMA", AltoKey::COMMA },
    { "QUOTE", AltoKey::QUOTE }, { "RIGHT_BRACKET", AltoKey::RIGHT_BRACKET }, { "BLANK_MIDDLE", AltoKey::BLANK_MIDDLE }, { "BLANK_TOP", AltoKey::BLANK_TOP }
  };
  CHECK(keys.size() == BootKeyNames::all().size());
  for (const auto& [name, key] : keys) {
    CHECK(BootKeyName::named(name) == key);
  }
}

TEST_CASE("BootKeyName refuses a name that is not of a key that a boot reads") {
  CHECK_THROWS_WITH_AS(BootKeyName::named("CTRL"), "no CTRL: it is not a key that a boot reads", std::invalid_argument);
}
