#ifndef ConsoleSessionHost_hpp
#define ConsoleSessionHost_hpp

#include "activity/AltoHardwareActivity.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/Speed.hpp"

#include <chrono>
#include <ostream>
#include <string>


class ConsoleSessionHost : public InterimSessionHost {
private:
  const std::chrono::steady_clock::time_point _start;
  std::ostream&                               _out;

public:
  explicit ConsoleSessionHost(std::ostream& out);

  double nowMillis() override;

  void showFrame() override;

  void showSpeed(const Speed& speed) override;

  void showActivity(const AltoHardwareActivity& activity, bool halted) override;

  void showHalt(const std::string& reason, long long cycles) override;

  void pagePrinted(const PrintTray& tray) override;

};


#endif
