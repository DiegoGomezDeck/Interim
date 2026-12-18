#ifndef AltoAlanSessionHost_hpp
#define AltoAlanSessionHost_hpp

#include "AltoIIActivity.hpp"
#include "Speed.hpp"

#include <string>


class AltoAlanSessionHost {
public:
  virtual ~AltoAlanSessionHost() {
  }

  virtual double nowMillis() = 0;

  virtual void showFrame() = 0;

  virtual void showSpeed(const Speed& speed) = 0;

  virtual void showActivity(const AltoIIActivity& activity, bool halted) = 0;

  virtual void showHalt(const std::string& reason, long long cycles) = 0;

};


#endif
