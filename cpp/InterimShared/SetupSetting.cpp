#include "SetupSetting.hpp"

#include "SharedConversions.hpp"

#include <stdexcept>


const std::string SetupSetting::ON                = "true";
const std::string SetupSetting::OFF               = "false";
const std::string SetupSetting::TITLE_BARS        = "titleBars";
const std::string SetupSetting::CABLE_AND_DEVICES = "cableAndDevices";
const std::string SetupSetting::HARDWARE_SOUND    = "hardwareSound";
const std::string SetupSetting::FANS_AND_MOTORS   = "fansAndMotors";
const std::string SetupSetting::ROOM_BUTTON       = "roomButton";
const std::string SetupSetting::ALTOS             = "altos";
const std::string SetupSetting::BACKGROUND        = "background";
const std::string SetupSetting::BORDER            = "border";

SetupSetting::SetupSetting(const std::string& name, const std::vector<std::string>& words, const std::string& standard) :
  _name(name),
  _words(words),
  _standard(standard)
{
}

SetupSetting SetupSetting::switchNamed(const std::string& name) {
  return SetupSetting(name, { OFF, ON }, ON);
}

std::vector<SetupSetting> SetupSetting::all() {
  std::vector<SetupSetting> settings;
  settings.push_back(switchNamed(TITLE_BARS));
  settings.push_back(switchNamed(CABLE_AND_DEVICES));
  settings.push_back(switchNamed(HARDWARE_SOUND));
  settings.push_back(switchNamed(FANS_AND_MOTORS));
  settings.push_back(switchNamed(ROOM_BUTTON));
  settings.push_back(SetupSetting(ALTOS, { "screen", "keyboard", "whole" }, "screen"));
  settings.push_back(SetupSetting(BACKGROUND, { "room", "black", "gray", "white", "beige", "dither" }, "room"));
  settings.push_back(SetupSetting(BORDER, { "none", "black", "white" }, "black"));
  return settings;
}

SetupSetting SetupSetting::named(const std::string& name) {
  for (const SetupSetting& setting : all()) {
    if (setting.name() == name) {
      return setting;
    }
  }
  throw std::invalid_argument("Setup has no " + name);
}

const std::string& SetupSetting::name() const {
  return _name;
}

const std::vector<std::string>& SetupSetting::words() const {
  return _words;
}

const std::string& SetupSetting::standard() const {
  return _standard;
}

bool SetupSetting::isSwitch() const {
  return _words.back() == ON;
}

int SetupSetting::indexOf(const std::string& word) const {
  for (int index = 0; index < SharedConversions::toInt(_words.size()); index++) {
    if (_words[SharedConversions::toIndex(index)] == word) {
      return index;
    }
  }
  return NOT_A_WORD;
}

bool SetupSetting::accepts(const std::string& word) const {
  return indexOf(word) != NOT_A_WORD;
}
