#ifndef QuietSessionHost_hpp
#define QuietSessionHost_hpp

#include "session/InterimSessionHost.hpp"

#include <string>


class QuietSessionHost : public InterimSessionHost {
public:
  double nowMillis() override {
    return 0;
  }

  void showFrame() override {
  }

  void showSpeed(const Speed& speed) override {
  }

  void showActivity(const AltoHardwareActivity& activity, bool halted) override {
  }

  void showHalt(const std::string& reason, long long cycles) override {
  }

  void pagePrinted(const PrintTray& tray) override {
  }

};


#endif
