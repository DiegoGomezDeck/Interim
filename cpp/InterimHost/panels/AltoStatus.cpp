#include "AltoStatus.hpp"

#include "panels/InfoText.hpp"
#include "session/SpeedText.hpp"


AltoStatus::AltoStatus() :
  _text(InfoText::running()),
  _state(InfoText::running()),
  _isWarning(false),
  _isHalted(false)
{
}

void AltoStatus::showPower(bool on) {
  _text      = on ? InfoText::running() : InfoText::off();
  _state     = _text;
  _isWarning = false;
  _isHalted  = false;
}

void AltoStatus::showSpeed(const Speed& speed) {
  if (_isHalted) {
    return;
  }
  _text      = SpeedText::withFrameTime(speed);
  _isWarning = speed.isBelowRealTime();
}

void AltoStatus::showHalt(const std::string& reason, long long cycles) {
  _text      = InfoText::halted(reason, cycles);
  _state     = InfoText::halted();
  _isWarning = true;
  _isHalted  = true;
}

const std::string& AltoStatus::text() const {
  return _text;
}

const std::string& AltoStatus::state() const {
  return _state;
}

bool AltoStatus::isWarning() const {
  return _isWarning;
}
