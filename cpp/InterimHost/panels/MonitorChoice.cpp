#include "MonitorChoice.hpp"

static const std::string PORTRAIT  = "Altos only, portrait";
static const std::string LANDSCAPE = "Altos only, landscape";


MonitorChoice::MonitorChoice() :
  MonitorChoice("Mirror", "The same as this screen", 0, true)
{
}

MonitorChoice::MonitorChoice(const std::string& name, const std::string& detail, int quarterTurns, bool isMirror) :
  _name(name),
  _detail(detail),
  _quarterTurns(quarterTurns),
  _isMirror(isMirror)
{
}

const std::vector<MonitorChoice>& MonitorChoice::all() {
  static const std::vector<MonitorChoice> choices = {
    MonitorChoice(),
    MonitorChoice(PORTRAIT, "Monitor turned clockwise", -1, false),
    MonitorChoice(PORTRAIT, "Monitor turned counterclockwise", 1, false),
    MonitorChoice(LANDSCAPE, "Monitor not turned", 0, false)
  };
  return choices;
}

const std::string& MonitorChoice::name() const {
  return _name;
}

const std::string& MonitorChoice::detail() const {
  return _detail;
}

bool MonitorChoice::isMirror() const {
  return _isMirror;
}

int MonitorChoice::quarterTurns() const {
  return _quarterTurns;
}

PageSize MonitorChoice::pageOn(const PageSize& monitor) const {
  return _quarterTurns == 0 ? monitor : PageSize(monitor.height(), monitor.width());
}

bool MonitorChoice::operator==(const MonitorChoice& other) const {
  return _name == other._name && _detail == other._detail;
}
