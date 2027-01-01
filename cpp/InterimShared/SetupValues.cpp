#include "SetupValues.hpp"

#include "SetupSetting.hpp"


SetupValues::SetupValues() :
  _words()
{
}

SetupValues::SetupValues(const std::map<std::string, std::string>& words) :
  _words(words)
{
}

SetupValues SetupValues::ofInterim() {
  std::map<std::string, std::string> words;
  for (const SetupSetting& setting : SetupSetting::all()) {
    words[setting.name()] = setting.standard();
  }
  return SetupValues(words);
}

bool SetupValues::isEmpty() const {
  return _words.empty();
}

bool SetupValues::has(const std::string& setting) const {
  return _words.count(setting) > 0;
}

const std::string& SetupValues::word(const std::string& setting) const {
  return _words.at(setting);
}

bool SetupValues::isOn(const std::string& setting) const {
  return word(setting) == SetupSetting::ON;
}

SetupValues SetupValues::with(const std::string& setting, const std::string& word) const {
  std::map<std::string, std::string> words;
  words[setting] = word;
  return SetupValues(words).over(*this);
}

SetupValues SetupValues::withSwitch(const std::string& setting, bool on) const {
  return with(setting, on ? SetupSetting::ON : SetupSetting::OFF);
}

SetupValues SetupValues::without(const std::string& setting) const {
  std::map<std::string, std::string> words = _words;
  words.erase(setting);
  return SetupValues(words);
}

SetupValues SetupValues::over(const SetupValues& under) const {
  std::map<std::string, std::string> words;
  for (const SetupSetting& setting : SetupSetting::all()) {
    const std::string& name = setting.name();
    if (has(name)) {
      words[name] = word(name);
    }
    else if (under.has(name)) {
      words[name] = under.word(name);
    }
  }
  return SetupValues(words);
}

bool SetupValues::areThoseOf(const SetupValues& that) const {
  for (const SetupSetting& setting : SetupSetting::all()) {
    const std::string& name = setting.name();
    if (has(name) != that.has(name) || (has(name) && !(word(name) == that.word(name)))) {
      return false;
    }
  }
  return true;
}
