#include "RoomSetup.hpp"

#include "SetupSetting.hpp"


RoomSetup::RoomSetup(const KeptSetup& kept, const SetupValues& last, const SetupValues& proposal) :
  _kept(kept),
  _last(last),
  _proposal(proposal)
{
}

SetupValues RoomSetup::values() const {
  return _kept.isEmpty() ? silencedValues().over(_proposal).over(_last).over(SetupValues::ofInterim()) : _kept.values();
}

SetupValues RoomSetup::silencedValues() const {
  SetupValues silenced;
  for (const SetupSetting& setting : SetupSetting::all()) {
    if (staysOff(setting.name())) {
      silenced = silenced.withSwitch(setting.name(), false);
    }
  }
  return silenced;
}

SetupValues RoomSetup::taking(const SetupValues& chosen) const {
  return _proposal.over(chosen);
}

SetupOrigin RoomSetup::origin() const {
  if (!_kept.isEmpty()) {
    return SetupOrigin::YOURS;
  }
  if (!_proposal.isEmpty()) {
    return SetupOrigin::PROPOSED;
  }
  return _last.isEmpty() ? SetupOrigin::INTERIM : SetupOrigin::LAST_DEMO;
}

bool RoomSetup::asks() const {
  return _kept.isEmpty() || !_kept.skips() || (differences() > 0 && !_kept.hasAnswered(_proposal));
}

bool RoomSetup::skips() const {
  return _kept.skips();
}

const SetupValues& RoomSetup::proposal() const {
  return _proposal;
}

bool RoomSetup::differs(const std::string& setting) const {
  return !_kept.isEmpty() && _proposal.has(setting) && !(_proposal.word(setting) == _kept.values().word(setting));
}

int RoomSetup::differences() const {
  int differences = 0;
  for (const SetupSetting& setting : SetupSetting::all()) {
    if (differs(setting.name())) {
      differences++;
    }
  }
  return differences;
}

bool RoomSetup::staysOff(const std::string& setting) const {
  const bool isOrnament = setting == SetupSetting::HARDWARE_SOUND || setting == SetupSetting::FANS_AND_MOTORS;
  return isOrnament && _kept.isEmpty() && _last.has(setting) && !_last.isOn(setting) && _proposal.has(setting) && _proposal.isOn(setting);
}

KeptSetup RoomSetup::started(const SetupValues& values, bool skips) const {
  return _kept.with(values, skips).answering(_proposal);
}
