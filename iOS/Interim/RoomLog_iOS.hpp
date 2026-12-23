#ifndef RoomLog_iOS_hpp
#define RoomLog_iOS_hpp

#import <Foundation/Foundation.h>

#include "room/RoomLockObserver.hpp"
#include "session/Speed.hpp"

#include <string>


class RoomLog_iOS : public RoomLockObserver {
private:
  static void log(const std::string& line);

public:
  static std::string lineForWait(double millis);

  static std::string lineForReady(const std::string& alto, double millis);

  static std::string lineForSpeed(const std::string& alto, const Speed& speed);

  static std::string lineForDevice(NSProcessInfoThermalState thermalState, bool lowPowerMode);

  static void device(NSProcessInfoThermalState thermalState, bool lowPowerMode);

  void hostWaited(double millis) override;

  void ready(const std::string& alto, double millis);

  void ran(const std::string& alto, const Speed& speed);

};


#endif
