#ifndef InterimSessionHost_hpp
#define InterimSessionHost_hpp

#include "activity/AltoHardwareActivity.hpp"
#include "session/MillisClock.hpp"
#include "session/PrintTrayListener.hpp"
#include "session/Speed.hpp"

#include <string>


class InterimSessionHost : public MillisClock, public PrintTrayListener {
public:
  virtual ~InterimSessionHost() {
  }

  virtual void showFrame() = 0;

  virtual void showSpeed(const Speed& speed) = 0;

  virtual void showActivity(const AltoHardwareActivity& activity, bool halted) = 0;

  virtual void showHalt(const std::string& reason, long long cycles) = 0;

};


#endif
