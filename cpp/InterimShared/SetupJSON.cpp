#include "SetupJSON.hpp"

#include <stdexcept>


const std::string SetupJSON::NONE      = "";
const std::string SetupJSON::SETUP     = "setup";
const std::string SetupJSON::SEPARATOR = ", ";

SetupValues SetupJSON::read(const FlatJSONObject& object) {
  SetupValues values;
  for (const SetupSetting& setting : SetupSetting::all()) {
    const std::string word = wordIn(object, setting);
    if (setting.accepts(word)) {
      values = values.with(setting.name(), word);
    }
  }
  return values;
}

std::string SetupJSON::wordIn(const FlatJSONObject& object, const SetupSetting& setting) {
  if (setting.isSwitch()) {
    return object.isBoolean(setting.name()) ? object.said(setting.name()) : NONE;
  }
  return object.textOr(setting.name(), NONE);
}

SetupValues SetupJSON::readText(const std::string& text) {
  try {
    return read(FlatJSONObject(text));
  }
  catch (const std::invalid_argument& unreadable) {
    return SetupValues();
  }
}

SetupValues SetupJSON::proposedIn(const FlatJSONObject& room) {
  return room.isObject(SETUP) ? read(room.object(SETUP)) : SetupValues();
}

std::string SetupJSON::textOf(const SetupValues& values) {
  std::string members;
  for (const SetupSetting& setting : SetupSetting::all()) {
    if (values.has(setting.name())) {
      members += (members.empty() ? NONE : SEPARATOR) + member(setting, values.word(setting.name()));
    }
  }
  return "{" + members + "}";
}

std::string SetupJSON::member(const SetupSetting& setting, const std::string& word) {
  return quoted(setting.name()) + ": " + (setting.isSwitch() ? word : quoted(word));
}

std::string SetupJSON::quoted(const std::string& text) {
  return "\"" + text + "\"";
}

std::string SetupJSON::putIn(const std::string& json, const SetupValues& values) {
  return FlatJSONObject(json).with(SETUP, textOf(values));
}
