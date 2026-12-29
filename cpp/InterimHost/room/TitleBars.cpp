#include "TitleBars.hpp"

#include "room/HiddenTitle.hpp"
#include "room/TitleAbove.hpp"
#include "room/TitleOnTheMonitor.hpp"
#include "room/TurnedTitle.hpp"


static const TitleAbove        ABOVE;
static const TurnedTitle       TURNED;
static const HiddenTitle       HIDDEN_ABOVE(ABOVE);
static const HiddenTitle       HIDDEN_TURNED(TURNED);
static const TitleOnTheMonitor ON_THE_MONITOR;

TitleBars::TitleBars(const TitlePlace& above, const TitlePlace& turned) :
  _above(&above),
  _turned(&turned)
{
}

TitleBars TitleBars::shown() {
  return TitleBars(ABOVE, TURNED);
}

TitleBars TitleBars::hidden() {
  return TitleBars(HIDDEN_ABOVE, HIDDEN_TURNED);
}

TitleBars TitleBars::onTheMonitors() {
  return TitleBars(ON_THE_MONITOR, ON_THE_MONITOR);
}

const TitlePlace& TitleBars::above() const {
  return *_above;
}

const TitlePlace& TitleBars::turned() const {
  return *_turned;
}
