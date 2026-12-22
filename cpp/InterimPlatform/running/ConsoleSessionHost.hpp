#ifndef ConsoleSessionHost_hpp
#define ConsoleSessionHost_hpp

#include "activity/AltoHardwareActivity.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/MillisClock.hpp"
#include "session/Speed.hpp"

#include <ostream>
#include <string>


class ConsoleSessionHost : public InterimSessionHost {
private:
  MillisClock* const _clock;
  std::ostream&      _out;

public:
  ConsoleSessionHost(MillisClock* clock, std::ostream& out);

  double nowMillis() override;

  void showFrame() override;

  void showSpeed(const Speed& speed) override;

  void showActivity(const AltoHardwareActivity& activity, bool halted) override;

  void showHalt(const std::string& reason, long long cycles) override;

  void pagePrinted(const PrintTray& tray) override;

};


#endif
