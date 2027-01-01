#include "KeptSetup.hpp"

#include "SetupJSON.hpp"

#include <stdexcept>


const std::string KeptSetup::SETUP       = "setup";
const std::string KeptSetup::SKIPS_SETUP = "skipsSetup";
const std::string KeptSetup::ANSWERED    = "answered";
const std::string KeptSetup::SEPARATOR   = ", ";

KeptSetup::KeptSetup(const SetupValues& values, bool skips, const std::vector<SetupValues>& answered) :
  _values(values),
  _skips(skips),
  _answered(answered)
{
}

KeptSetup KeptSetup::none() {
  return KeptSetup(SetupValues(), true, std::vector<SetupValues>());
}

KeptSetup KeptSetup::read(const std::string& text) {
  try {
    return in(FlatJSONObject(text));
  }
  catch (const std::invalid_argument& unreadable) {
    return none();
  }
}

KeptSetup KeptSetup::in(const FlatJSONObject& record) {
  const SetupValues values = SetupJSON::proposedIn(record);
  return values.isEmpty() ? none() : KeptSetup(values.over(SetupValues::ofInterim()), !record.isBoolean(SKIPS_SETUP) || record.flag(SKIPS_SETUP), answeredIn(record));
}

std::vector<SetupValues> KeptSetup::answeredIn(const FlatJSONObject& record) {
  std::vector<SetupValues> answered;
  if (record.isList(ANSWERED)) {
    for (const FlatJSONObject& proposal : record.list(ANSWERED)) {
      answered.push_back(SetupJSON::read(proposal));
    }
  }
  return answered;
}

bool KeptSetup::isEmpty() const {
  return _values.isEmpty();
}

const SetupValues& KeptSetup::values() const {
  return _values;
}

bool KeptSetup::skips() const {
  return _skips;
}

bool KeptSetup::hasAnswered(const SetupValues& proposal) const {
  for (const SetupValues& answered : _answered) {
    if (answered.areThoseOf(proposal)) {
      return true;
    }
  }
  return false;
}

KeptSetup KeptSetup::with(const SetupValues& values, bool skips) const {
  return KeptSetup(values.over(SetupValues::ofInterim()), skips, _answered);
}

KeptSetup KeptSetup::answering(const SetupValues& proposal) const {
  if (proposal.isEmpty() || hasAnswered(proposal)) {
    return *this;
  }
  std::vector<SetupValues> answered = _answered;
  answered.push_back(proposal);
  return KeptSetup(_values, _skips, answered);
}

std::string KeptSetup::text() const {
  const std::string skips = _skips ? "true" : "false";
  return "{\"" + SETUP + "\": " + SetupJSON::textOf(_values) + ", \"" + SKIPS_SETUP + "\": " + skips + ", \"" + ANSWERED + "\": [" + answeredText() + "]}";
}

std::string KeptSetup::answeredText() const {
  std::string text;
  for (const SetupValues& proposal : _answered) {
    text += (text.empty() ? "" : SEPARATOR) + SetupJSON::textOf(proposal);
  }
  return text;
}
